#include "patch_archive.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <system_error>

#include "common.h"
#include "patcher.h"
#include "process.h"
#include "zip.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

std::atomic<uint64_t> g_temp_counter{0};

std::string unique_suffix() {
  const auto now =
      std::chrono::high_resolution_clock::now().time_since_epoch().count();
  return std::to_string(now) + "-" +
         std::to_string(g_temp_counter.fetch_add(1));
}

fs::path parent_or_current(const fs::path& path) {
  fs::path parent = path.parent_path();
  if (parent.empty()) parent = fs::current_path();
  return parent;
}

bool is_within(const fs::path& base, const fs::path& candidate) {
  std::error_code ec;
  const fs::path canonical_base = fs::weakly_canonical(base, ec);
  const fs::path canonical_candidate = fs::weakly_canonical(candidate, ec);
  if (ec) return false;
  const std::string base_text = canonical_base.string();
  const std::string candidate_text = canonical_candidate.string();
  if (candidate_text == base_text) return true;
  const std::string prefix =
      base_text + std::string(1, static_cast<char>(fs::path::preferred_separator));
  return candidate_text.rfind(prefix, 0) == 0;
}

bool collect_zip_entries(const fs::path& root,
                         std::vector<ZipEntry>& entries, std::string& error) {
  std::error_code ec;
  for (fs::recursive_directory_iterator it(root, ec), end; it != end;
       it.increment(ec)) {
    if (ec) {
      error = "Cannot read archive staging directory: " + ec.message();
      return false;
    }
    const fs::path& path = it->path();
    if (it->is_symlink(ec)) {
      error = "Refusing to pack a symbolic link: " + to_utf8(path);
      return false;
    }
    if (!it->is_regular_file(ec)) continue;
    const fs::path relative = fs::relative(path, root, ec);
    if (ec) {
      error = "Cannot compute archive entry path: " + ec.message();
      return false;
    }
    ZipEntry entry;
    entry.name = relative.generic_string();
    entry.data = read_file(path);
    entries.push_back(std::move(entry));
  }
  return true;
}

}  // namespace

bool is_zip_path(const std::string& path) {
  return lower_ascii(to_utf8(from_utf8(path).extension())) == ".zip";
}

bool is_7z_path(const std::string& path) {
  return lower_ascii(to_utf8(from_utf8(path).extension())) == ".7z";
}

bool is_archive_path(const std::string& path) {
  return is_zip_path(path) || is_7z_path(path);
}

std::string create_temp_directory(const std::string& base_dir,
                                  const std::string& prefix) {
  std::error_code ec;
  fs::path base = base_dir.empty() ? fs::temp_directory_path(ec)
                                   : from_utf8(base_dir);
  if (ec) base = fs::temp_directory_path(ec);
  fs::create_directories(base, ec);
  if (ec) return {};
  for (int attempt = 0; attempt < 100; ++attempt) {
    const fs::path candidate = base / (prefix + unique_suffix());
    std::error_code create_error;
    if (fs::create_directory(candidate, create_error)) {
      return to_utf8(candidate);
    }
    if (create_error &&
        create_error != std::errc::file_exists) {
      return {};
    }
  }
  return {};
}

bool extract_archive_safe(const std::string& archive_path,
                          const std::string& dest_dir, std::string& error,
                          ToolResolver* resolver) {
  std::error_code ec;
  const fs::path dest = from_utf8(dest_dir);
  fs::create_directories(dest, ec);
  if (ec) {
    error = "Cannot create extraction directory: " + ec.message();
    return false;
  }

  if (is_zip_path(archive_path)) {
    return zip_extract_to_dir(archive_path, dest_dir, error);
  }

  if (!is_7z_path(archive_path)) {
    error = "Unsupported archive type: " + archive_path;
    return false;
  }

  ToolResolver owned;
  ToolResolver* tools = resolver ? resolver : &owned;
  const std::string seven_zip = tools->seven_zip();
  if (seven_zip.empty()) {
    error = "7-Zip executable not found. Install 7-Zip (7zz/7z) or set OPENROM_7Z.";
    return false;
  }

  const fs::path staging = dest / (".openrom-stage-" + unique_suffix());
  fs::create_directories(staging, ec);
  if (ec) {
    error = "Cannot create archive staging directory: " + ec.message();
    return false;
  }

  const ProcessResult result = run_process(
      seven_zip,
      {"x", "-y", "-bd", "-bso0", "-o" + to_utf8(staging), "--", archive_path},
      nullptr);
  if (!result.started || result.exit_code != 0) {
    error = !trim(result.stderr_tail).empty()
                ? "7-Zip extraction failed: " + trim(result.stderr_tail)
                : "7-Zip extraction failed.";
    fs::remove_all(staging, ec);
    return false;
  }

  // 7-Zip sanitises paths, but verify the staged tree before moving anything
  // into the extraction root so a hostile archive can never escape it.
  for (fs::recursive_directory_iterator it(staging, ec), end; it != end;
       it.increment(ec)) {
    if (ec) {
      error = "Cannot inspect extracted archive: " + ec.message();
      fs::remove_all(staging, ec);
      return false;
    }
    if (it->is_symlink(ec)) {
      error = "Malicious archive entry detected (symlink): " +
              to_utf8(it->path());
      fs::remove_all(staging, ec);
      return false;
    }
    if (!is_within(staging, it->path())) {
      error = "Malicious archive entry detected (Zip Slip): " +
              to_utf8(it->path());
      fs::remove_all(staging, ec);
      return false;
    }
  }

  for (fs::directory_iterator it(staging, ec), end; it != end;
       it.increment(ec)) {
    if (ec) break;
    const fs::path target = dest / it->path().filename();
    std::error_code move_error;
    fs::rename(it->path(), target, move_error);
    if (move_error) {
      error = "Cannot stage extracted archive: " + move_error.message();
      fs::remove_all(staging, ec);
      return false;
    }
  }
  fs::remove_all(staging, ec);
  return true;
}

bool pack_directory_to_archive(const std::string& src_dir,
                               const std::string& archive_path,
                               std::string& error,
                               ToolResolver* resolver) {
  std::error_code ec;
  const fs::path src = from_utf8(src_dir);
  const fs::path dest = from_utf8(archive_path);
  if (!fs::is_directory(src, ec)) {
    error = "Archive source directory not found: " + src_dir;
    return false;
  }
  fs::create_directories(parent_or_current(dest), ec);
  if (ec) {
    error = "Cannot create output directory: " + ec.message();
    return false;
  }
  const fs::path temp = fs::absolute(
      parent_or_current(dest) /
      (dest.filename().string() + ".openrom-pack-" + unique_suffix()));

  if (is_zip_path(archive_path)) {
    std::vector<ZipEntry> entries;
    if (!collect_zip_entries(src, entries, error)) return false;
    if (!zip_create(to_utf8(temp), entries, error)) {
      fs::remove(temp, ec);
      return false;
    }
  } else if (is_7z_path(archive_path)) {
    ToolResolver owned;
    ToolResolver* tools = resolver ? resolver : &owned;
    const std::string seven_zip = tools->seven_zip();
    if (seven_zip.empty()) {
      error = "7-Zip executable not found. Install 7-Zip (7zz/7z) or set OPENROM_7Z.";
      return false;
    }
    const ProcessResult result = run_process(
        seven_zip, {"a", "-t7z", "-y", "-bd", "-bso0", "--", to_utf8(temp), "."},
        nullptr, nullptr, src_dir);
    if (!result.started || result.exit_code != 0) {
      error = !trim(result.stderr_tail).empty()
                  ? "7-Zip packing failed: " + trim(result.stderr_tail)
                  : "7-Zip packing failed.";
      fs::remove(temp, ec);
      return false;
    }
  } else {
    error = "Unsupported archive type: " + archive_path;
    return false;
  }

  if (!fs::is_regular_file(temp, ec)) {
    error = "Archive writer produced no output.";
    fs::remove(temp, ec);
    return false;
  }
  fs::remove(dest, ec);
  fs::rename(temp, dest, ec);
  if (ec) {
    error = "Cannot finalize archive: " + ec.message();
    fs::remove(temp, ec);
    return false;
  }
  return true;
}

std::string find_rom_in_directory(const std::string& root) {
  std::error_code ec;
  fs::path best;
  uintmax_t best_size = 0;
  for (fs::recursive_directory_iterator it(from_utf8(root), ec), end; it != end;
       it.increment(ec)) {
    if (ec) break;
    if (it->is_symlink(ec) || !it->is_regular_file(ec)) continue;
    const std::string path = to_utf8(it->path());
    if (is_supported_patch(path)) continue;
    const std::string ext = lower_ascii(to_utf8(it->path().extension()));
    if (ext == ".json" || ext == ".txt" || ext == ".nfo" || ext == ".md" ||
        ext == ".sfv" || ext == ".md5" || ext == ".sha1") {
      continue;
    }
    const uintmax_t size = it->file_size(ec);
    if (size >= best_size) {
      best_size = size;
      best = it->path();
    }
  }
  return best.empty() ? std::string() : to_utf8(best);
}

std::vector<std::string> find_patches_in_directory(const std::string& root) {
  std::vector<std::string> patches;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(from_utf8(root), ec), end; it != end;
       it.increment(ec)) {
    if (ec) break;
    if (it->is_symlink(ec) || !it->is_regular_file(ec)) continue;
    const std::string path = to_utf8(it->path());
    if (is_supported_patch(path)) patches.push_back(path);
  }
  std::sort(patches.begin(), patches.end());
  return patches;
}

}  // namespace openrom
