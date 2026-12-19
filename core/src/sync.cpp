#include "sync.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <map>
#include <regex>
#include <set>
#include <sstream>

#include "common.h"
#include "converter.h"
#include "detector.h"
#include "hash.h"
#include "organize.h"
#include "presets.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

std::string canonical_path(const std::string& path) {
  std::error_code ec;
  const fs::path canonical = fs::weakly_canonical(from_utf8(path), ec);
  return ec ? path : to_utf8(canonical);
}

std::string strip_disc_tags(std::string name) {
  static const std::regex disc(
      R"(\s*[\(\[](?:disc|disk|cd)\s*\d+[\)\]])", std::regex::icase);
  static const std::regex disc_dash(
      R"(\s*[-–]\s*(?:disc|disk|cd)\s*\d+)", std::regex::icase);
  name = std::regex_replace(name, disc, "");
  name = std::regex_replace(name, disc_dash, "");
  return trim(name);
}

std::string display_title(const std::string& path) {
  const std::string name = basename(from_utf8(path));
  const auto dot = name.find_last_of('.');
  std::string stem = dot == std::string::npos ? name : name.substr(0, dot);
  stem = strip_disc_tags(stem);
  static const std::regex tags(R"(\s*[\(\[](?:usa|europe|japan|world|rev[^\)\]]*)[\)\]])",
                               std::regex::icase);
  stem = std::regex_replace(stem, tags, "");
  return trim(stem);
}

std::string normalized_title(const std::string& path) {
  std::string value = lower_ascii(display_title(path));
  std::string out;
  out.reserve(value.size());
  for (unsigned char c : value) {
    if (std::isalnum(c)) out.push_back(static_cast<char>(c));
  }
  return out;
}

int edition_score(const std::string& path) {
  const std::string name = lower_ascii(basename(from_utf8(path)));
  int score = 0;
  if (name.find("usa") != std::string::npos) score += 40;
  if (name.find("world") != std::string::npos) score += 35;
  if (name.find("europe") != std::string::npos) score += 20;
  if (name.find("japan") != std::string::npos) score += 10;
  if (name.find("rev 1") != std::string::npos ||
      name.find("rev1") != std::string::npos) {
    score += 5;
  }
  if (name.find("beta") != std::string::npos ||
      name.find("proto") != std::string::npos ||
      name.find("demo") != std::string::npos) {
    score -= 50;
  }
  return score;
}

double compression_ratio(const std::string& format, const std::string& compression) {
  const std::string f = upper_ascii(format);
  if (f == "CHD") return compression == "Max" ? 0.55 : 0.65;
  if (f == "CSO" || f == "ZSO" || f == "CISO") return 0.70;
  if (f == "RVZ") return 0.55;
  if (f == "WIA") return 0.58;
  if (f == "GCZ") return 0.65;
  return 1.0;
}

std::string extension_of_source(const std::string& path) {
  const std::string name = basename(from_utf8(path));
  const auto dot = name.find_last_of('.');
  return dot == std::string::npos ? std::string() : name.substr(dot + 1);
}

std::string stem_of_source(const std::string& path) {
  const std::string name = basename(from_utf8(path));
  const auto dot = name.find_last_of('.');
  return dot == std::string::npos ? name : name.substr(0, dot);
}

std::string target_extension(const std::string& format,
                             const std::string& source) {
  const std::string f = upper_ascii(format);
  if (f == "CHD") return "chd";
  if (f == "CSO") return "cso";
  if (f == "ZSO") return "zso";
  if (f == "CISO") return "ciso";
  if (f == "RVZ") return "rvz";
  if (f == "WIA") return "wia";
  if (f == "GCZ") return "gcz";
  if (f == "WBFS") return "wbfs";
  if (f == "ECM") return "ecm";
  return extension_of_source(source);
}

std::string destination_name(const std::string& source,
                             const std::string& format,
                             bool copy) {
  if (copy) return basename(from_utf8(source));
  const std::string ext = target_extension(format, source);
  return get_output_name(basename(from_utf8(source)), "." + ext);
}


bool is_preferred(const SyncOptions& options, const std::string& path) {
  if (options.preferred_paths.empty()) return false;
  const std::string canonical = canonical_path(path);
  for (const auto& preferred : options.preferred_paths) {
    if (canonical_path(preferred) == canonical) return true;
  }
  return false;
}

void apply_retroachievements_preference(const SyncOptions& options,
                                        SyncResult& result) {
  if (!options.prefer_retroachievements) return;
  std::map<std::string, std::vector<size_t>> groups;
  for (size_t i = 0; i < result.items.size(); ++i) {
    const auto& item = result.items[i];
    if (item.action == "skip") continue;
    groups[normalized_title(item.source_path) + "|" + item.platform].push_back(i);
  }
  for (auto& group : groups) {
    auto& indexes = group.second;
    if (indexes.size() < 2) continue;
    size_t winner = indexes.front();
    bool found_preferred = false;
    for (size_t index : indexes) {
      if (is_preferred(options, result.items[index].source_path)) {
        winner = index;
        found_preferred = true;
        break;
      }
    }
    if (!found_preferred) {
      int best = edition_score(result.items[winner].source_path);
      for (size_t index : indexes) {
        const int score = edition_score(result.items[index].source_path);
        if (score > best) {
          best = score;
          winner = index;
        }
      }
    }
    for (size_t index : indexes) {
      if (index == winner) continue;
      auto& item = result.items[index];
      item.action = "skip";
      item.reason = found_preferred
                        ? "duplicate; RetroAchievements-preferred edition selected"
                        : "duplicate; preferred edition selected";
    }
  }
}

void recompute_totals(SyncResult& result, const SyncOptions& options) {
  result.estimated_bytes = 0;
  result.required_bytes = 0;
  for (const auto& item : result.items) {
    if (item.action == "skip") continue;
    result.estimated_bytes += item.estimated_bytes;
    result.required_bytes += item.estimated_bytes;
    if (options.verify_after &&
        (upper_ascii(item.format) == "CSO" ||
         upper_ascii(item.format) == "ZSO" ||
         upper_ascii(item.format) == "CISO")) {
      // CSO verification decompresses to a temporary ISO next to the output.
      result.required_bytes += item.source_bytes;
    }
  }
  // Leave a little headroom for filesystem metadata and M3U playlists.
  result.required_bytes += result.required_bytes / 20;
  fs::path space_path = from_utf8(options.target_folder);
  std::error_code space_ec;
  while (!space_path.empty() && !fs::exists(space_path, space_ec)) {
    const fs::path parent = space_path.parent_path();
    if (parent == space_path) break;
    space_path = parent;
  }
  result.free_bytes = free_space_bytes(space_path);
  result.total_bytes = total_space_bytes(space_path);
  result.enough_space =
      result.free_bytes == 0 || static_cast<uint64_t>(result.required_bytes) <=
                                   result.free_bytes;
}

void write_m3u_files(const SyncResult& result) {
  std::map<std::string, std::vector<const SyncItem*>> groups;
  for (const auto& item : result.items) {
    if (!item.m3u || item.destination_path.empty()) continue;
    if (item.action == "skip" && item.reason != "already-present") continue;
    if (!path_exists(from_utf8(item.destination_path))) continue;
    const std::string dir = dirname(from_utf8(item.destination_path));
    groups[dir + "|" + normalized_title(item.source_path)].push_back(&item);
  }
  for (const auto& group : groups) {
    auto items = group.second;
    if (items.size() < 2) continue;
    std::sort(items.begin(), items.end(), [](const SyncItem* a, const SyncItem* b) {
      return a->source_path < b->source_path;
    });
    const std::string dir = dirname(from_utf8(items.front()->destination_path));
    const std::string title = display_title(items.front()->source_path);
    if (title.empty()) continue;
    std::error_code ec;
    fs::create_directories(from_utf8(dir), ec);
    std::ofstream out(from_utf8(dir) / from_utf8(title + ".m3u"),
                      std::ios::binary | std::ios::trunc);
    if (!out) continue;
    for (const auto* item : items) {
      out << basename(from_utf8(item->destination_path)) << "\n";
    }
  }
}

}  // namespace

SyncResult sync_handheld(const SyncOptions& options) {
  SyncResult result;
  result.source_folder = options.source_folder;
  result.target_folder = options.target_folder;
  result.frontend = options.frontend;

  std::error_code ec;
  if (!fs::is_directory(from_utf8(options.source_folder), ec)) {
    result.error = "Source folder not found: " + options.source_folder;
    return result;
  }
  if (!options.dry_run) {
    fs::create_directories(from_utf8(options.target_folder), ec);
  }

  const std::string target_canonical =
      canonical_path(options.target_folder);
  for (auto it =
           fs::recursive_directory_iterator(from_utf8(options.source_folder), ec);
       it != fs::recursive_directory_iterator(); ++it) {
    if (ec) break;
    const auto& entry = *it;
    const std::string canonical = canonical_path(to_utf8(entry.path()));
    if (!target_canonical.empty() &&
        (canonical == target_canonical ||
         canonical.rfind(target_canonical + std::string(1, fs::path::preferred_separator), 0) == 0)) {
      if (entry.is_directory()) it.disable_recursion_pending();
      continue;
    }
    if (!entry.is_regular_file()) continue;
    const std::string path = to_utf8(entry.path());
    FileInfo info;
    std::string detect_error;
    if (!detect_file(path, info, detect_error) || info.format == "UNKNOWN") {
      continue;
    }
    ++result.scanned;

    PresetPlan plan = plan_emulator_preset(
        options.preset, info.platform, info.format, 1);
    if (!plan.known) {
      result.error = plan.explanation;
      return result;
    }

    SyncItem item;
    item.source_path = path;
    item.platform = info.platform;
    item.source_bytes = info.size_bytes;
    const bool copy = plan.copy_original || plan.target_format.empty() ||
                      upper_ascii(plan.target_format) == upper_ascii(info.format);
    item.format = copy ? info.format : plan.target_format;
    item.action = copy ? "copy" : "convert";
    item.m3u = plan.auto_m3u;
    item.estimated_bytes =
        copy ? item.source_bytes
             : static_cast<int64_t>(static_cast<double>(item.source_bytes) *
                                    compression_ratio(item.format,
                                                      plan.compression));

    std::string system;
    if (!options.frontend.empty()) {
      system = frontend_system_folder(options.frontend, info.platform);
    }
    const std::string name =
        destination_name(path, item.format, copy);
    fs::path dest = from_utf8(options.target_folder);
    if (!system.empty()) dest /= from_utf8(system);
    dest /= from_utf8(name);
    item.destination_path = to_utf8(dest);

    if (path_exists(dest)) {
      item.action = "skip";
      item.reason = "already-present";
    }
    result.items.push_back(std::move(item));
  }

  apply_retroachievements_preference(options, result);
  recompute_totals(result, options);

  if (!options.dry_run && !result.enough_space) {
    result.error = "Not enough free space on the target: need " +
                   human_bytes(result.required_bytes) + ", have " +
                   human_bytes(static_cast<int64_t>(result.free_bytes)) + ".";
    return result;
  }

  if (!options.dry_run) {
    Converter converter;
    for (auto& item : result.items) {
      if (item.action == "skip") {
        ++result.skipped;
        continue;
      }
      const fs::path dest = from_utf8(item.destination_path);
      std::error_code mk_ec;
      fs::create_directories(dest.parent_path(), mk_ec);
      if (mk_ec) {
        item.error = "Failed to create " + dest.parent_path().string();
        ++result.failed;
        continue;
      }

      if (item.action == "copy") {
        std::error_code cp_ec;
        fs::copy_file(from_utf8(item.source_path), dest,
                      fs::copy_options::overwrite_existing, cp_ec);
        if (cp_ec) {
          item.error = "Copy failed: " + cp_ec.message();
          ++result.failed;
          continue;
        }
        if (options.verify_after || options.delete_source) {
          std::string source_hash;
          std::string dest_hash;
          std::string hash_error;
          if (!sha256_file(item.source_path, source_hash, hash_error) ||
              !sha256_file(item.destination_path, dest_hash, hash_error) ||
              source_hash != dest_hash) {
            item.error = "Copy verification failed: " + hash_error;
            ++result.failed;
            continue;
          }
        }
        if (options.delete_source) {
          std::error_code rm_ec;
          fs::remove(from_utf8(item.source_path), rm_ec);
          if (rm_ec) {
            item.error = "Copied but could not delete source: " +
                         rm_ec.message();
            ++result.failed;
            continue;
          }
        }
        ++result.copied;
        continue;
      }

      ConversionJob job;
      job.filepath = item.source_path;
      job.output_dir = to_utf8(dest.parent_path());
      job.target_format = item.format;
      PresetPlan plan = plan_emulator_preset(
          options.preset, item.platform, extension_of_source(item.source_path), 1);
      job.compression = plan.compression.empty() ? "Normal" : plan.compression;
      job.media = plan.media;
      job.verify_after = options.verify_after;
      job.delete_source = options.delete_source;
      if (!converter.convert(job)) {
        item.error = job.error;
        ++result.failed;
        continue;
      }
      if (!path_exists(dest)) {
        // The encoder may normalise the filename; adopt the produced file.
        bool renamed = false;
        const std::string stem = lower_ascii(stem_of_source(item.source_path));
        for (const auto& entry : fs::directory_iterator(dest.parent_path(), ec)) {
          if (!entry.is_regular_file()) continue;
          if (lower_ascii(stem_of_source(to_utf8(entry.path()))) == stem) {
            std::error_code rn_ec;
            fs::rename(entry.path(), dest, rn_ec);
            renamed = !rn_ec;
            if (renamed) break;
          }
        }
        if (!renamed) {
          item.error = "Converted output not found at " + item.destination_path;
          ++result.failed;
          continue;
        }
      }
      ++result.converted;
    }

    write_m3u_files(result);
    result.skipped = 0;
    for (const auto& item : result.items) {
      if (item.action == "skip") ++result.skipped;
    }
  }

  result.success = result.error.empty() && result.failed == 0;
  if (!result.success && result.error.empty()) {
    result.error = std::to_string(result.failed) + " item(s) failed.";
  }
  return result;
}

std::string sync_result_json(const SyncResult& result) {
  std::ostringstream os;
  os << "{"
     << "\"success\":" << json_bool(result.success) << ","
     << "\"error\":" << json_string(result.error) << ","
     << "\"source_folder\":" << json_string(result.source_folder) << ","
     << "\"target_folder\":" << json_string(result.target_folder) << ","
     << "\"frontend\":" << json_string(result.frontend) << ","
     << "\"free_bytes\":" << result.free_bytes << ","
     << "\"total_bytes\":" << result.total_bytes << ","
     << "\"estimated_bytes\":" << result.estimated_bytes << ","
     << "\"required_bytes\":" << result.required_bytes << ","
     << "\"enough_space\":" << json_bool(result.enough_space) << ","
     << "\"scanned\":" << result.scanned << ","
     << "\"skipped\":" << result.skipped << ","
     << "\"converted\":" << result.converted << ","
     << "\"copied\":" << result.copied << ","
     << "\"failed\":" << result.failed << ","
     << "\"items\":[";
  for (size_t i = 0; i < result.items.size(); ++i) {
    const auto& item = result.items[i];
    if (i) os << ",";
    os << "{"
       << "\"source\":" << json_string(item.source_path) << ","
       << "\"destination\":" << json_string(item.destination_path) << ","
       << "\"platform\":" << json_string(item.platform) << ","
       << "\"format\":" << json_string(item.format) << ","
       << "\"action\":" << json_string(item.action) << ","
       << "\"reason\":" << json_string(item.reason) << ","
       << "\"size_bytes\":" << item.source_bytes << ","
       << "\"estimated_bytes\":" << item.estimated_bytes << ","
       << "\"error\":" << json_string(item.error) << "}";
  }
  os << "]}";
  return os.str();
}

}  // namespace openrom
