#include "dcp.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

#include "common.h"
#include "process.h"
#include "zip.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

std::string unique_suffix() {
  return std::to_string(
      std::chrono::steady_clock::now().time_since_epoch().count());
}

std::string lower_path(std::string value) {
  std::replace(value.begin(), value.end(), '\\', '/');
  return lower_ascii(value);
}

bool same_content(const fs::path& left, const fs::path& right) {
  std::error_code ec;
  if (!fs::exists(left, ec) || !fs::exists(right, ec)) return false;
  if (fs::file_size(left, ec) != fs::file_size(right, ec)) return false;
  return read_file(left) == read_file(right);
}

std::vector<fs::path> list_files(const fs::path& root) {
  std::vector<fs::path> files;
  std::error_code ec;
  for (const auto& item : fs::recursive_directory_iterator(root, ec)) {
    if (ec) break;
    if (item.is_regular_file()) files.push_back(item.path());
  }
  return files;
}

bool encode_xdelta(const std::string& binary, const fs::path& original,
                   const fs::path& modified, const fs::path& output) {
  const ProcessResult result =
      run_process(binary, {"-e", "-s", original.string(), modified.string(),
                           output.string()},
                  nullptr);
  return result.started && result.exit_code == 0 && fs::exists(output);
}

}  // namespace

DcpResult dcp_build(const std::string& original_dir,
                    const std::string& modified_dir,
                    const std::string& output_path, bool use_xdelta,
                    ToolResolver* resolver) {
  DcpResult result;
  const fs::path original_root = from_utf8(original_dir);
  const fs::path modified_root = from_utf8(modified_dir);
  std::error_code ec;
  if (!fs::is_directory(original_root, ec)) {
    result.error = "Original disc directory not found: " + original_dir;
    return result;
  }
  if (!fs::is_directory(modified_root, ec)) {
    result.error = "Modified disc directory not found: " + modified_dir;
    return result;
  }

  ToolResolver local;
  ToolResolver* tools = resolver ? resolver : &local;
  const std::string xdelta = tools->resolve("xdelta3");
  const fs::path temp_dir =
      fs::temp_directory_path(ec) / from_utf8("openrom_dcp_" + unique_suffix());
  fs::create_directories(temp_dir, ec);

  std::vector<ZipEntry> entries;
  int diffed = 0;
  int added = 0;
  bool ipbin_added = false;
  int patch_index = 0;

  for (const auto& modified_file : list_files(modified_root)) {
    const std::string relative =
        fs::relative(modified_file, modified_root, ec).generic_string();
    const std::string normalized = lower_path(relative);

    if (normalized == "bootsector/ip.bin" || normalized == "ip.bin") {
      fs::path original_ipbin = original_root / "bootsector" / "IP.BIN";
      if (!fs::exists(original_ipbin, ec)) original_ipbin = original_root / "IP.BIN";
      if (!fs::exists(original_ipbin, ec) || !same_content(original_ipbin, modified_file)) {
        ZipEntry entry;
        entry.name = "bootsector/IP.BIN";
        entry.data = read_file(modified_file);
        entries.push_back(std::move(entry));
        ipbin_added = true;
      }
      continue;
    }
    if (normalized.rfind("bootsector/", 0) == 0) continue;

    const fs::path original_file = original_root / from_utf8(relative);
    if (!fs::exists(original_file, ec)) {
      ZipEntry entry;
      entry.name = relative;
      entry.data = read_file(modified_file);
      entries.push_back(std::move(entry));
      ++added;
      continue;
    }
    if (same_content(original_file, modified_file)) continue;

    bool encoded = false;
    if (use_xdelta) {
      const fs::path patch_path =
          temp_dir / from_utf8("patch_" + std::to_string(patch_index++) + ".xd");
      if (encode_xdelta(xdelta, original_file, modified_file, patch_path)) {
        ZipEntry entry;
        entry.name = "xdelta/" + relative + ".xdelta";
        entry.data = read_file(patch_path);
        entries.push_back(std::move(entry));
        ++diffed;
        encoded = true;
      }
    }
    if (!encoded) {
      ZipEntry entry;
      entry.name = relative;
      entry.data = read_file(modified_file);
      entries.push_back(std::move(entry));
      ++added;
    }
  }

  std::sort(entries.begin(), entries.end(),
            [](const ZipEntry& a, const ZipEntry& b) { return a.name < b.name; });

  const fs::path output_file = from_utf8(output_path);
  if (!output_file.parent_path().empty()) {
    fs::create_directories(output_file.parent_path(), ec);
  }
  std::string error;
  if (!zip_create(output_path, entries, error)) {
    result.error = error;
    fs::remove_all(temp_dir, ec);
    return result;
  }
  fs::remove_all(temp_dir, ec);
  (void)diffed;
  (void)added;
  (void)ipbin_added;
  result.success = true;
  return result;
}

namespace {

bool path_within(const fs::path& base, const fs::path& candidate) {
  const std::string base_text = fs::weakly_canonical(base).string();
  const std::string candidate_text = fs::weakly_canonical(candidate).string();
  if (candidate_text == base_text) return true;
  const std::string prefix =
      base_text + std::string(1, static_cast<char>(fs::path::preferred_separator));
  return candidate_text.rfind(prefix, 0) == 0;
}

bool copy_tree(const fs::path& source, const fs::path& destination) {
  std::error_code ec;
  for (const auto& item : fs::recursive_directory_iterator(source, ec)) {
    if (ec) return false;
    if (!item.is_regular_file()) continue;
    const fs::path relative = fs::relative(item.path(), source, ec);
    const fs::path target = destination / relative;
    fs::create_directories(target.parent_path(), ec);
    fs::copy_file(item.path(), target, fs::copy_options::overwrite_existing, ec);
    if (ec) return false;
  }
  return true;
}

bool move_tree(const fs::path& source, const fs::path& destination) {
  std::error_code ec;
  std::vector<fs::path> files;
  for (const auto& item : fs::recursive_directory_iterator(source, ec)) {
    if (ec) return false;
    if (item.is_regular_file()) files.push_back(item.path());
  }
  for (const auto& file : files) {
    const fs::path relative = fs::relative(file, source, ec);
    const fs::path target = destination / relative;
    fs::create_directories(target.parent_path(), ec);
    if (fs::exists(target, ec)) fs::remove(target, ec);
    fs::rename(file, target, ec);
    if (ec) {
      fs::copy_file(file, target, fs::copy_options::overwrite_existing, ec);
      fs::remove(file, ec);
    }
    if (ec) return false;
  }
  return true;
}

}  // namespace

DcpResult dcp_apply(const std::string& dcp_path, const std::string& disc_dir,
                    const std::string& output_dir, bool ignore_checksum,
                    ToolResolver* resolver) {
  DcpResult result;
  const fs::path dcp = from_utf8(dcp_path);
  const fs::path disc = from_utf8(disc_dir);
  std::error_code ec;
  if (!fs::is_regular_file(dcp, ec)) {
    result.error = "DCP file not found: " + dcp_path;
    return result;
  }
  if (!fs::is_directory(disc, ec)) {
    result.error = "Disc directory not found: " + disc_dir;
    return result;
  }

  const fs::path source = fs::weakly_canonical(disc);
  const fs::path requested = fs::weakly_canonical(from_utf8(output_dir));
  const std::string source_text = source.string();
  const std::string prefix =
      source_text + std::string(1, static_cast<char>(fs::path::preferred_separator));
  if (requested.string() == source_text || requested.string().rfind(prefix, 0) == 0) {
    result.error = "Output directory must be outside the source disc directory.";
    return result;
  }

  const fs::path staging =
      from_utf8(output_dir) / from_utf8(".openrom-staging-" + unique_suffix());
  fs::create_directories(staging, ec);
  if (!copy_tree(disc, staging)) {
    fs::remove_all(staging, ec);
    result.error = "Could not stage source disc.";
    return result;
  }

  auto fail = [&](const std::string& message) {
    result.error = message;
    fs::remove_all(staging, ec);
    return result;
  };

  std::vector<ZipEntry> entries;
  std::string error;
  if (!zip_list(dcp_path, entries, error)) {
    return fail(error);
  }

  std::vector<ZipEntry> xdelta_entries;
  const fs::path base = fs::weakly_canonical(staging);
  for (const auto& entry : entries) {
    if (!is_safe_zip_path(entry.name)) {
      return fail("Malicious archive entry detected (Path Traversal): " + entry.name);
    }
    const fs::path destination = base / from_utf8(entry.name);
    if (!path_within(base, destination)) {
      return fail("Malicious archive entry detected (Path Traversal): " + entry.name);
    }
    const std::string normalized = lower_path(entry.name);
    if (normalized == "bootsector/ip.bin") {
      if (!write_file(base / "IP.BIN", entry.data)) {
        return fail("Could not write IP.BIN.");
      }
      result.ipbin_replaced = true;
      continue;
    }
    if (normalized.rfind("xdelta/", 0) == 0) {
      if (!entry.is_dir) xdelta_entries.push_back(entry);
      continue;
    }
    if (entry.is_dir) continue;
    if (!write_file(destination, entry.data)) {
      return fail("Could not write patched file: " + entry.name);
    }
    ++result.files_patched;
  }

  if (!xdelta_entries.empty()) {
    ToolResolver local;
    ToolResolver* tools = resolver ? resolver : &local;
    const std::string xdelta = tools->resolve("xdelta3");
    const fs::path temp_dir =
        fs::temp_directory_path(ec) / from_utf8("openrom_dcp_apply_" + unique_suffix());
    fs::create_directories(temp_dir, ec);

    for (const auto& entry : xdelta_entries) {
      std::string relative = entry.name;
      if (relative.rfind("xdelta/", 0) == 0) relative = relative.substr(7);
      else if (relative.rfind("xdelta\\", 0) == 0) relative = relative.substr(7);
      std::replace(relative.begin(), relative.end(), '\\', '/');
      const std::string lower = lower_ascii(relative);
      for (const char* ext : {".xdelta3", ".xdelta", ".xd", ".vcdiff"}) {
        const std::string suffix(ext);
        if (lower.size() >= suffix.size() &&
            lower.compare(lower.size() - suffix.size(), suffix.size(), suffix) == 0) {
          relative = relative.substr(0, relative.size() - suffix.size());
          break;
        }
      }
      const fs::path destination = base / from_utf8(relative);
      if (!path_within(base, destination)) {
        fs::remove_all(temp_dir, ec);
        return fail("Malicious archive entry detected (Path Traversal): " + entry.name);
      }
      if (!fs::exists(destination, ec)) continue;

      const fs::path patch_tmp =
          temp_dir / from_utf8("patch_" + std::to_string(result.xdelta_applied) + ".xd");
      if (!write_file(patch_tmp, entry.data)) continue;
      const fs::path patched = from_utf8(destination.string() + ".patched");
      std::vector<std::string> args = {"-d"};
      if (ignore_checksum) args.push_back("-n");
      args.push_back("-s");
      args.push_back(destination.string());
      args.push_back(patch_tmp.string());
      args.push_back(patched.string());
      const ProcessResult applied = run_process(xdelta, args, nullptr);
      if (applied.started && applied.exit_code == 0 && fs::exists(patched, ec)) {
        fs::rename(patched, destination, ec);
        if (!ec) {
          ++result.xdelta_applied;
          ++result.files_patched;
        }
      }
    }
    fs::remove_all(temp_dir, ec);
  }

  if (!move_tree(staging, from_utf8(output_dir))) {
    return fail("Could not commit patched disc.");
  }
  fs::remove_all(staging, ec);
  result.success = true;
  return result;
}

}  // namespace openrom
