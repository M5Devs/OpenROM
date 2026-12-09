#include "renamer.h"

#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <regex>
#include <set>

#include "common.h"
#include "config.h"
#include "hash.h"
#include "xml.h"

namespace openrom {
namespace {

std::string basename_of(const std::string& path) {
  return fs::path(from_utf8(path)).filename().string();
}

std::string stem_of(const std::string& path) {
  const std::string base = basename_of(path);
  const auto dot = base.find_last_of('.');
  return dot == std::string::npos ? base : base.substr(0, dot);
}

std::string extension_of(const std::string& path) {
  return lower_ascii(fs::path(from_utf8(path)).extension().string());
}

std::string trim_ascii(const std::string& value) {
  size_t begin = 0;
  size_t end = value.size();
  while (begin < end && std::isspace(static_cast<unsigned char>(value[begin]))) ++begin;
  while (end > begin && std::isspace(static_cast<unsigned char>(value[end - 1]))) --end;
  return value.substr(begin, end - begin);
}

size_t utf8_len(unsigned char lead) {
  if ((lead & 0x80) == 0) return 1;
  if ((lead & 0xE0) == 0xC0) return 2;
  if ((lead & 0xF0) == 0xE0) return 3;
  if ((lead & 0xF8) == 0xF0) return 4;
  return 1;
}

std::string truncate_utf8(const std::string& value, size_t max_bytes) {
  std::string out;
  size_t used = 0;
  for (size_t i = 0; i < value.size();) {
    const size_t len = utf8_len(static_cast<unsigned char>(value[i]));
    if (i + len > value.size() || used + len > max_bytes) break;
    out.append(value, i, len);
    used += len;
    i += len;
  }
  return out;
}

std::string truncate_name(const std::string& value, size_t max_bytes) {
  const auto dot = value.find_last_of('.');
  const bool has_ext = dot != std::string::npos && dot > 0 && dot + 1 < value.size();
  const std::string ext = has_ext ? value.substr(dot) : "";
  const std::string stem = has_ext ? value.substr(0, dot) : value;
  if (ext.size() >= max_bytes) return truncate_utf8(value, max_bytes);
  return truncate_utf8(stem, max_bytes - ext.size()) + ext;
}

std::string normalise_crc(const std::string& value) {
  std::string crc = lower_ascii(trim(value));
  if (!crc.empty() && crc.size() < 8) crc.insert(crc.begin(), 8 - crc.size(), '0');
  return crc;
}

std::string attr(const xml::StartElement& element, const std::string& name) {
  for (const auto& item : element.attributes) {
    if (item.name == name) return item.value;
  }
  return "";
}

const RomDatEntry* find_in_index(const std::map<std::string, RomDatEntry>& index,
                                 const std::string& crc, int64_t size) {
  auto it = index.find(crc + "_" + std::to_string(size));
  if (it != index.end()) return &it->second;
  it = index.find(crc + "_0");
  if (it != index.end()) return &it->second;
  it = index.find(crc);
  if (it != index.end() && (it->second.size == 0 || it->second.size == size)) {
    return &it->second;
  }
  return nullptr;
}

std::string clean_source(const std::string& url) {
  const std::string lower = lower_ascii(url);
  if (lower.find("no-intro") != std::string::npos) return "No-Intro";
  if (lower.find("redump") != std::string::npos) return "Redump";
  return "Unknown";
}

bool supported_extension(const std::string& ext) {
  static const std::set<std::string> kExt = {
      ".smc", ".sfc", ".nes", ".gba", ".gb",  ".gbc", ".n64", ".z64",
      ".v64", ".ndd", ".md",  ".gen", ".sms", ".gg",  ".32x", ".pce",
      ".iso", ".bin", ".img", ".chd", ".ws",  ".wsc", ".ngp", ".ngc",
      ".lnx", ".vb",  ".vec", ".a26", ".a52", ".j64"};
  return kExt.count(ext) > 0;
}

std::vector<std::string> tags_in(const std::string& filename) {
  static const std::regex tag(R"([\(\[](?:[^\)\]]*)[\)\]])");
  const std::string lower = lower_ascii(filename);
  std::vector<std::string> out;
  for (std::sregex_iterator it(lower.begin(), lower.end(), tag), end; it != end; ++it) {
    out.push_back(it->str());
  }
  return out;
}

bool tag_matches(const std::string& tag, const std::string& region) {
  if (region == "usa" || region == "us") {
    return tag.find("usa") != std::string::npos || tag.find("us,") != std::string::npos ||
           tag.find("us)") != std::string::npos || tag.find("america") != std::string::npos;
  }
  if (region == "europe" || region == "eur" || region == "eu") {
    return tag.find("europe") != std::string::npos || tag.find("eur") != std::string::npos ||
           tag.find("eu,") != std::string::npos || tag.find("eu)") != std::string::npos;
  }
  if (region == "japan" || region == "jpn" || region == "jp") {
    return tag.find("japan") != std::string::npos || tag.find("jpn") != std::string::npos ||
           tag.find("jp,") != std::string::npos || tag.find("jp)") != std::string::npos;
  }
  if (region == "world") return tag.find("world") != std::string::npos;
  return tag.find(region) != std::string::npos;
}

int region_rank(const std::string& filename, const std::vector<std::string>& priority) {
  const auto tags = tags_in(filename);
  for (size_t i = 0; i < priority.size(); ++i) {
    const std::string region = lower_ascii(trim_ascii(priority[i]));
    if (region.empty()) continue;
    for (const auto& tag : tags) {
      if (tag_matches(tag, region)) return static_cast<int>(i);
    }
  }
  return 9999;
}

int revision_level(const std::string& filename) {
  const std::string lower = lower_ascii(filename);
  static const std::regex rev(R"(\b(?:rev|revision)[\s\._]*([0-9a-z]+)\b)", std::regex::icase);
  std::smatch match;
  if (std::regex_search(lower, match, rev)) {
    const std::string value = match[1].str();
    try { return std::stoi(value); } catch (...) {
      if (value == "a") return 1;
      if (value == "b") return 2;
      if (value == "c") return 3;
      return 1;
    }
  }
  static const std::regex version(R"(\bv(\d+)(?:\.(\d+))?\b)", std::regex::icase);
  if (std::regex_search(lower, match, version)) {
    const int major = std::stoi(match[1].str());
    const int minor = match[2].matched ? std::stoi(match[2].str()) : 0;
    return major * 10 + minor;
  }
  return 0;
}

int pre_release_penalty(const std::string& filename) {
  static const std::vector<std::string> keywords = {
      "beta", "proto", "prototype", "demo", "sample", "prerelease", "pre-release"};
  for (const auto& tag : tags_in(filename)) {
    for (const auto& keyword : keywords) {
      if (tag.find(keyword) != std::string::npos) return 1000;
    }
  }
  return 0;
}

int dump_score(const std::string& filename) {
  int score = 0;
  if (filename.find("[!]") != std::string::npos) score += 10;
  if (filename.find("[b") != std::string::npos || filename.find("[h") != std::string::npos) score -= 10;
  return score;
}

}  // namespace

std::string safe_rom_filename(const std::string& name, const std::string& fallback) {
  std::string safe;
  for (unsigned char c : name) {
    if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' ||
        c == '<' || c == '>' || c == '|' || c < 0x20 || c == 0x7F) {
      safe.push_back('_');
    } else {
      safe.push_back(static_cast<char>(c));
    }
  }
  safe = trim_ascii(safe);
  while (!safe.empty() && (safe.back() == '.' || safe.back() == ' ')) safe.pop_back();
  if (safe.empty()) return fallback;
  static const std::regex reserved(R"(^(CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(\..*)?$)",
                                   std::regex::icase);
  if (std::regex_match(safe, reserved)) safe = "_" + safe;
  if (safe.size() > 200) safe = truncate_name(safe, 200);
  return safe.empty() ? fallback : safe;
}

std::string RomScanResult::suggested_filename() const {
  if (!matched || rom_name.empty()) return filename;
  return safe_rom_filename(rom_name, filename);
}

bool read_dat_header(const std::string& dat_path, DatHeaderInfo& out, std::string& error) {
  out = DatHeaderInfo{};
  bool in_header = false;
  std::string current_tag;
  const xml::StartHandler on_start = [&](const xml::StartElement& element) {
    current_tag = element.name;
    if (element.name == "header") in_header = true;
    if (element.name == "game") ++out.game_count;
  };
  const xml::TextHandler on_text = [&](const std::string& raw) {
    const std::string text = trim(raw);
    if (text.empty() || !in_header) return;
    if (current_tag == "name" && out.name.empty()) out.name = text;
    else if (current_tag == "url" && out.url.empty()) out.url = text;
  };
  const xml::EndHandler on_end = [&](const std::string& name) {
    if (name == "header") in_header = false;
    current_tag.clear();
  };
  if (!xml::scan_file(dat_path, on_start, on_end, on_text, error)) return false;
  if (out.name.empty()) out.name = basename_of(dat_path);
  out.source = clean_source(out.url);
  return true;
}

bool load_dat_index(const std::string& dat_path,
                    std::map<std::string, RomDatEntry>& index,
                    std::string& error) {
  index.clear();
  std::string game_name;
  std::string description;
  std::string text_tag;
  const xml::StartHandler on_start = [&](const xml::StartElement& element) {
    if (element.name == "game") {
      game_name = attr(element, "name");
      description.clear();
    } else if (element.name == "description") {
      text_tag = "description";
    } else if (element.name == "rom") {
      RomDatEntry entry;
      entry.name = game_name;
      entry.description = description.empty() ? game_name : description;
      entry.rom_name = attr(element, "name");
      const std::string size = trim(attr(element, "size"));
      if (!size.empty()) entry.size = std::strtoll(size.c_str(), nullptr, 10);
      entry.crc = normalise_crc(attr(element, "crc"));
      entry.md5 = lower_ascii(trim(attr(element, "md5")));
      entry.sha1 = lower_ascii(trim(attr(element, "sha1")));
      if (!entry.crc.empty()) {
        index[entry.crc + "_" + std::to_string(entry.size)] = entry;
        if (index.find(entry.crc) == index.end()) index[entry.crc] = entry;
      }
    }
  };
  const xml::TextHandler on_text = [&](const std::string& raw) {
    if (text_tag == "description") description = trim(raw);
  };
  const xml::EndHandler on_end = [&](const std::string& name) {
    if (name == "description") text_tag.clear();
  };
  return xml::scan_file(dat_path, on_start, on_end, on_text, error);
}

bool import_dat(const std::string& dat_path, nlohmann::json& out, std::string& error) {
  std::error_code ec;
  if (!fs::exists(from_utf8(dat_path), ec)) {
    error = "File not found: " + dat_path;
    return false;
  }
  DatHeaderInfo header;
  if (!read_dat_header(dat_path, header, error)) return false;
  std::string safe_name;
  for (char c : header.name) {
    const bool ok = std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '.' ||
                    c == '_' || c == '-' || c == '(' || c == ')';
    safe_name.push_back(ok ? c : '_');
  }
  if (safe_name.empty()) safe_name = "dat";
  const fs::path dats_dir = from_utf8(config_directory()) / "dats";
  fs::create_directories(dats_dir, ec);
  const fs::path stored = dats_dir / (safe_name + ".dat");
  fs::copy_file(from_utf8(dat_path), stored, fs::copy_options::overwrite_existing, ec);
  if (ec) {
    error = "Could not import DAT: " + ec.message();
    return false;
  }
  out = {{"name", header.name}, {"source", header.source}, {"system", header.name},
         {"game_count", header.game_count}, {"stored_path", to_utf8(stored)},
         {"url", header.url}};
  return true;
}

bool scan_folder(
    const std::string& folder, const std::vector<std::string>& dat_paths,
    std::vector<RomScanResult>& results, std::string& error,
    const std::function<void(const std::string&, double)>& on_progress,
    const std::function<void(const RomScanResult&)>& on_result) {
  results.clear();
  std::error_code ec;
  const fs::path root = from_utf8(folder);
  if (!fs::is_directory(root, ec)) {
    error = "Folder not found: " + folder;
    return false;
  }
  std::map<std::string, RomDatEntry> global_index;
  for (const auto& dat_path : dat_paths) {
    DatHeaderInfo header;
    std::string dat_error;
    if (!read_dat_header(dat_path, header, dat_error)) {
      if (on_progress) on_progress("[WARN] Skipped unreadable DAT: " + basename_of(dat_path), 0.0);
      continue;
    }
    std::map<std::string, RomDatEntry> index;
    if (!load_dat_index(dat_path, index, dat_error)) {
      if (on_progress) on_progress("[WARN] Skipped unreadable DAT: " + basename_of(dat_path), 0.0);
      continue;
    }
    for (auto& [key, entry] : index) {
      if (global_index.find(key) == global_index.end()) {
        entry.source = header.source;
        global_index[key] = entry;
      }
    }
  }
  std::vector<std::string> files;
  for (const auto& entry : fs::directory_iterator(root, ec)) {
    if (ec) break;
    if (!entry.is_regular_file(ec)) continue;
    const std::string filename = basename_of(to_utf8(entry.path()));
    if (supported_extension(extension_of(filename))) files.push_back(filename);
  }
  std::sort(files.begin(), files.end());
  for (const auto& filename : files) {
    RomScanResult result;
    result.filepath = to_utf8(root / from_utf8(filename));
    result.filename = filename;
    uint32_t crc = 0;
    std::string hash_error;
    if (!crc32_file(result.filepath, crc, hash_error)) {
      result.error = hash_error;
    } else {
      char hex[9]{};
      std::snprintf(hex, sizeof(hex), "%08x", crc);
      result.crc32 = lower_ascii(hex);
      const int64_t size = static_cast<int64_t>(path_size(from_utf8(result.filepath)));
      const RomDatEntry* match = find_in_index(global_index, result.crc32, size);
      if (match) {
        result.matched = true;
        result.canonical_name = match->name;
        result.rom_name = match->rom_name;
        result.dat_source = match->source;
      }
    }
    if (on_progress) on_progress(filename, 100.0);
    results.push_back(result);
    if (on_result) on_result(result);
  }
  return true;
}

std::vector<RenameResult> rename_roms(
    const std::vector<RomScanResult>& results, bool dry_run,
    const std::function<void(const RenameResult&)>& on_renamed) {
  std::vector<RenameResult> output;
  for (const auto& scan : results) {
    if (!scan.matched) continue;
    const std::string suggested = scan.suggested_filename();
    if (scan.filename == suggested) continue;
    RenameResult result;
    result.original_path = scan.filepath;
    const fs::path folder = from_utf8(scan.filepath).parent_path();
    const fs::path target = folder / from_utf8(suggested);
    result.new_path = to_utf8(target);
    std::error_code ec;
    const fs::path real_folder = fs::weakly_canonical(folder, ec);
    if (ec) {
      result.error = ec.message();
      output.push_back(result);
      if (on_renamed) on_renamed(result);
      continue;
    }
    const fs::path real_parent = fs::weakly_canonical(target.parent_path(), ec);
    if (ec || real_parent != real_folder) {
      result.error = "Refusing to rename outside the target folder: " + suggested;
      output.push_back(result);
      if (on_renamed) on_renamed(result);
      continue;
    }
    try {
      if (!dry_run) {
        if (fs::exists(target, ec) &&
            fs::weakly_canonical(target, ec) !=
                fs::weakly_canonical(from_utf8(scan.filepath), ec)) {
          result.error = "Target already exists: " + suggested;
        } else {
          fs::rename(from_utf8(scan.filepath), target, ec);
          if (ec) result.error = ec.message();
          else result.success = true;
        }
      } else {
        result.success = true;
      }
    } catch (const std::exception& e) {
      result.error = e.what();
    }
    output.push_back(result);
    if (on_renamed) on_renamed(result);
  }
  return output;
}

nlohmann::json OneGOneRFileResult::to_json() const {
  return {{"original_path", original_path}, {"filename", filename},
          {"clean_title", clean_title}, {"is_winner", is_winner},
          {"destination_path", destination_path}, {"reason", reason}};
}

nlohmann::json OneGOneRSummary::to_json() const {
  nlohmann::json list = nlohmann::json::array();
  for (const auto& result : results) list.push_back(result.to_json());
  return {{"total_files", total_files}, {"kept_count", kept_count},
          {"moved_count", moved_count}, {"results", list}};
}

bool is_companion_file(const std::string& filepath) {
  static const std::set<std::string> companions = {
      ".cue", ".m3u", ".m3u8", ".sav", ".srm", ".cht", ".txt", ".nfo",
      ".jpg", ".png", ".jpeg", ".xml", ".dat", ".bak", ".ini"};
  const std::string filename = lower_ascii(basename_of(filepath));
  const std::string ext = extension_of(filename);
  if (companions.count(ext)) return true;
  static const std::regex state(R"(^\.(?:st|state|s)\d+$)", std::regex::icase);
  if (ext == ".state" || std::regex_match(ext, state)) return true;
  if (ext == ".bin") {
    static const std::regex track(R"([\s\(\._-]track[\s\._-]*\d+)", std::regex::icase);
    if (std::regex_search(filename, track)) return true;
  }
  return false;
}

std::string extract_clean_title(const std::string& filename) {
  const std::string title = stem_of(filename);
  static const std::regex tag(R"([\(\[](?:[^\)\]]*)[\)\]])");
  static const std::regex disc(
      R"(^[\(\[]\s*(?:disc|cd|disk|tape|side)[\s\._-]*[a-z0-9\s_-]+\s*[\)\]])",
      std::regex::icase);
  std::string out;
  size_t last = 0;
  for (std::sregex_iterator it(title.begin(), title.end(), tag), end; it != end; ++it) {
    out.append(title, last, static_cast<size_t>(it->position()) - last);
    const std::string value = it->str();
    if (std::regex_match(value, disc)) out += value;
    last = static_cast<size_t>(it->position() + it->length());
  }
  out.append(title, last, std::string::npos);
  std::string collapsed;
  bool space = false;
  for (char c : out) {
    if (std::isspace(static_cast<unsigned char>(c))) {
      space = true;
    } else {
      if (space && !collapsed.empty()) collapsed.push_back(' ');
      space = false;
      collapsed.push_back(c);
    }
  }
  return trim_ascii(collapsed);
}

bool filter_1g1r(const std::string& folder_path,
                 const std::vector<std::string>& region_priority, bool dry_run,
                 bool move_duplicates, OneGOneRSummary& summary,
                 std::string& error) {
  summary = OneGOneRSummary{};
  std::error_code ec;
  const fs::path root = from_utf8(folder_path);
  if (!fs::is_directory(root, ec)) {
    error = "Folder does not exist: " + folder_path;
    return false;
  }
  std::vector<std::string> files;
  for (const auto& entry : fs::directory_iterator(root, ec)) {
    if (ec) break;
    if (!entry.is_regular_file(ec)) continue;
    const std::string filename = basename_of(to_utf8(entry.path()));
    if (!filename.empty() && filename[0] == '.') continue;
    if (is_companion_file(filename)) continue;
    files.push_back(to_utf8(entry.path()));
  }
  summary.total_files = static_cast<int>(files.size());

  std::map<std::string, std::vector<std::string>> clusters;
  std::vector<std::string> order;
  for (const auto& file : files) {
    const std::string clean = extract_clean_title(basename_of(file));
    if (clean.empty()) continue;
    if (clusters.find(clean) == clusters.end()) order.push_back(clean);
    clusters[clean].push_back(file);
  }

  const fs::path duplicate_dir = root / "_duplicates";
  for (const auto& clean : order) {
    auto& list = clusters[clean];
    std::sort(list.begin(), list.end(), [&](const std::string& a, const std::string& b) {
      const std::string fa = basename_of(a);
      const std::string fb = basename_of(b);
      const int pre_a = pre_release_penalty(fa);
      const int pre_b = pre_release_penalty(fb);
      if (pre_a != pre_b) return pre_a < pre_b;
      const int rank_a = region_rank(fa, region_priority);
      const int rank_b = region_rank(fb, region_priority);
      if (rank_a != rank_b) return rank_a < rank_b;
      const int rev_a = revision_level(fa);
      const int rev_b = revision_level(fb);
      if (rev_a != rev_b) return rev_a > rev_b;
      const int dump_a = dump_score(fa);
      const int dump_b = dump_score(fb);
      if (dump_a != dump_b) return dump_a > dump_b;
      return fa < fb;
    });

    const std::string winner = basename_of(list.front());
    summary.results.push_back({list.front(), winner, clean, true, "",
                               "Preferred regional/revision version"});
    ++summary.kept_count;
    for (size_t i = 1; i < list.size(); ++i) {
      const std::string duplicate = list[i];
      const std::string duplicate_name = basename_of(duplicate);
      const fs::path destination = duplicate_dir / from_utf8(duplicate_name);
      if (!dry_run && move_duplicates) {
        fs::create_directories(duplicate_dir, ec);
        if (fs::exists(destination, ec)) fs::remove(destination, ec);
        fs::rename(from_utf8(duplicate), destination, ec);
      }
      summary.results.push_back({duplicate, duplicate_name, clean, false,
                                 to_utf8(destination),
                                 "Duplicate of " + winner});
      ++summary.moved_count;
    }
  }
  return true;
}

}  // namespace openrom
