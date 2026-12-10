#include "compressor.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <regex>
#include <set>
#include <sstream>

#include "common.h"
#include "process.h"
#include "zip.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

const std::set<std::string> kExcludedExtensions = {
    ".chd", ".cso", ".ciso", ".rvz", ".7z", ".zip", ".gz", ".zst",
    ".csz", ".zso"};

std::string seven_zip_level(const std::string& level) {
  if (level == "fast") return "1";
  if (level == "ultra") return "9";
  return "5";
}

std::string unique_suffix() {
  return std::to_string(
      std::chrono::steady_clock::now().time_since_epoch().count());
}

bool is_unsafe_archive_path(const std::string& raw) {
  if (raw.empty() || raw.find('\0') != std::string::npos) return true;
  if (raw.front() == '/' || raw.front() == '\\') return true;
  if (raw.size() >= 2 &&
      std::isalpha(static_cast<unsigned char>(raw[0])) && raw[1] == ':') {
    return true;
  }
  std::string normalized = raw;
  std::replace(normalized.begin(), normalized.end(), '\\', '/');
  std::stringstream stream(normalized);
  std::string part;
  while (std::getline(stream, part, '/')) {
    if (part == "..") return true;
  }
  return false;
}

struct SevenZipEntryInfo {
  std::string path;
  std::string attributes;
  std::string encrypted;
};

bool parse_7z_listing(const std::string& output,
                      std::vector<SevenZipEntryInfo>& entries,
                      bool& header_encrypted) {
  entries.clear();
  header_encrypted = false;
  std::stringstream stream(output);
  std::string line;
  bool after_separator = false;
  SevenZipEntryInfo current;
  bool have_current = false;

  auto flush = [&]() {
    if (have_current && !current.path.empty()) entries.push_back(current);
    current = {};
    have_current = false;
  };

  while (std::getline(stream, line)) {
    const std::string text = trim(line);
    if (!after_separator) {
      if (std::regex_match(text, std::regex(R"(^-{3,}$)"))) {
        after_separator = true;
        continue;
      }
      if (text.rfind("Encrypted =", 0) == 0 &&
          trim(text.substr(std::string("Encrypted =").size())) == "+") {
        header_encrypted = true;
      }
      continue;
    }
    if (text.empty() || text == "----------") {
      flush();
      continue;
    }
    const auto equals = text.find(" = ");
    if (equals == std::string::npos) continue;
    const std::string key = trim(text.substr(0, equals));
    const std::string value = text.substr(equals + 3);
    if (key == "Path") {
      if (have_current) flush();
      current.path = value;
      have_current = true;
    } else if (key == "Attributes") {
      current.attributes = value;
    } else if (key == "Encrypted") {
      current.encrypted = value;
    }
  }
  flush();
  return true;
}

}  // namespace

Compressor::Compressor(ToolResolver* resolver, LogCallback log,
                       ProgressCallback progress)
    : resolver_(resolver), log_callback_(std::move(log)),
      progress_callback_(std::move(progress)) {
  if (!resolver_) {
    owned_resolver_ = std::make_unique<ToolResolver>();
    resolver_ = owned_resolver_.get();
  }
}

const char* Compressor::seven_zip_not_found_message() {
  return "7-Zip executable not found. Install 7-Zip (7zz/7z) or set OPENROM_7Z.";
}

void Compressor::log(const std::string& message) {
  if (log_callback_) log_callback_(message);
}

void Compressor::update_progress(CompressionJob& job, double percent) {
  job.progress = std::clamp(percent, 0.0, 100.0);
  if (progress_callback_) progress_callback_(job, job.progress);
}

bool Compressor::is_already_compressed(const std::string& path) {
  return kExcludedExtensions.count(lower_ascii(to_utf8(from_utf8(path).extension()))) > 0;
}

bool Compressor::compress(CompressionJob& job) {
  if (lower_ascii(job.format) == "extract") return extract(job);

  if (!path_exists(from_utf8(job.filepath)) &&
      !fs::is_directory(from_utf8(job.filepath))) {
    job.status = "Failed";
    job.error = "File or directory not found: " + job.filepath;
    log("[ERROR] " + job.error);
    return false;
  }
  if (is_already_compressed(job.filepath)) {
    job.status = "Done";
    job.progress = 100.0;
    job.error = "Skipped (already compressed)";
    log("[SKIP] " + basename(from_utf8(job.filepath)) +
        " is already compressed. Skipped.");
    update_progress(job, 100.0);
    return true;
  }

  const bool is_7z = lower_ascii(job.format) == "7z" ||
                     lower_ascii(job.format) == ".7z";
  job.status = "Compressing";
  update_progress(job, 0.0);
  fs::create_directories(from_utf8(job.output_dir));

  const bool ok = is_7z ? compress_7z(job) : compress_zip(job);
  if (ok) {
    job.status = "Done";
    job.progress = 100.0;
    update_progress(job, 100.0);
    if (job.delete_source) delete_source(job.filepath);
    return true;
  }
  job.status = "Failed";
  return false;
}

bool Compressor::extract(CompressionJob& job) {
  if (!path_exists(from_utf8(job.filepath))) {
    job.status = "Failed";
    job.error = "Archive file not found: " + job.filepath;
    log("[ERROR] " + job.error);
    return false;
  }
  const bool is_7z = lower_ascii(to_utf8(from_utf8(job.filepath).extension())) == ".7z";
  job.status = "Extracting";
  update_progress(job, 0.0);
  fs::create_directories(from_utf8(job.output_dir));

  const bool ok = is_7z ? extract_7z(job) : extract_zip(job);
  if (ok) {
    job.status = "Done";
    job.progress = 100.0;
    update_progress(job, 100.0);
    if (job.delete_source) delete_source(job.filepath);
    return true;
  }
  job.status = "Failed";
  return false;
}

bool Compressor::compress_zip(CompressionJob& job) {
  const fs::path source = from_utf8(job.filepath);
  const std::string base = to_utf8(source.stem());
  const fs::path out = from_utf8(job.output_dir) / from_utf8(base + ".zip");
  log("[ZIP] Compressing " + basename(source) + " → " + basename(out));

  std::vector<ZipEntry> entries;
  std::error_code ec;
  if (fs::is_regular_file(source, ec)) {
    ZipEntry entry;
    entry.name = basename(source);
    const auto data = read_file(source);
    entry.data = data;
    entries.push_back(std::move(entry));
  } else if (fs::is_directory(source, ec)) {
    for (const auto& item : fs::recursive_directory_iterator(source, ec)) {
      if (ec) break;
      if (!item.is_regular_file()) continue;
      ZipEntry entry;
      entry.name = fs::relative(item.path(), source, ec).generic_string();
      entry.data = read_file(item.path());
      entries.push_back(std::move(entry));
    }
  }

  std::string error;
  if (!zip_create(to_utf8(out), entries, error)) {
    job.error = error;
    log("[ERROR] " + error);
    return false;
  }
  update_progress(job, 100.0);
  return true;
}

bool Compressor::extract_zip(CompressionJob& job) {
  log("[UNZIP] Extracting " + basename(from_utf8(job.filepath)) + " → " +
      job.output_dir);
  std::string error;
  const bool ok = zip_extract_to_dir(
      job.filepath, job.output_dir, error,
      [&](size_t done, size_t total) {
        const double percent =
            total == 0 ? 100.0 : static_cast<double>(done) / total * 100.0;
        update_progress(job, percent);
      });
  if (!ok) {
    job.error = error;
    log("[ERROR] " + error);
  }
  return ok;
}

bool Compressor::compress_7z(CompressionJob& job) {
  const std::string seven_zip = resolver_->seven_zip();
  if (seven_zip.empty()) {
    job.error = seven_zip_not_found_message();
    log(std::string("[ERROR] ") + job.error);
    return false;
  }
  const fs::path source = from_utf8(job.filepath);
  const std::string base = basename(source);
  const fs::path parent = source.parent_path();
  const fs::path final_path = from_utf8(job.output_dir) / from_utf8(base + ".7z");
  const fs::path temp_path =
      from_utf8(job.output_dir) / from_utf8(base + ".7z.part-" + unique_suffix());

  std::error_code ec;
  if (fs::exists(temp_path, ec)) fs::remove(temp_path, ec);
  log("[7Z] Compressing " + base + " -> " + base + ".7z (level " +
      job.level + ")");

  const std::vector<std::string> args = {
      "a", "-t7z", "-mx=" + seven_zip_level(lower_ascii(job.level)), "-y",
      "-bd", "-bso0", "--", to_utf8(temp_path), base};
  const ProcessResult result = run_process(
      seven_zip, args,
      [&](const std::string& line, bool /*is_stderr*/) {
        if (!trim(line).empty()) log("  " + trim(line));
      },
      nullptr, to_utf8(parent));

  if (!result.started || result.exit_code != 0) {
    job.error = !result.stderr_tail.empty() ? trim(result.stderr_tail)
                                            : "7-Zip compression failed";
    log("[ERROR] " + job.error);
    fs::remove(temp_path, ec);
    return false;
  }
  if (!fs::exists(temp_path, ec)) {
    job.error = "7-Zip reported success but produced no archive.";
    log("[ERROR] " + job.error);
    return false;
  }
  if (fs::exists(final_path, ec)) fs::remove(final_path, ec);
  fs::rename(temp_path, final_path, ec);
  if (ec) {
    job.error = "Failed to finalise archive: " + ec.message();
    log("[ERROR] " + job.error);
    return false;
  }
  update_progress(job, 100.0);
  return true;
}

bool Compressor::extract_7z(CompressionJob& job) {
  const std::string seven_zip = resolver_->seven_zip();
  if (seven_zip.empty()) {
    job.error = seven_zip_not_found_message();
    log(std::string("[ERROR] ") + job.error);
    return false;
  }

  std::string listing_output;
  const ProcessResult listing = run_process(
      seven_zip, {"l", "-slt", "-y", "--", job.filepath},
      [&](const std::string& line, bool /*is_stderr*/) {
        listing_output += line + "\n";
      });
  if (!listing.started || listing.exit_code != 0) {
    if (lower_ascii(listing_output).find("password") != std::string::npos) {
      job.error = "encrypted archives are not supported";
    } else {
      job.error = "7-Zip could not read the archive: " + trim(listing.stderr_tail);
    }
    log("[ERROR] " + job.error);
    return false;
  }

  std::vector<SevenZipEntryInfo> entries;
  bool header_encrypted = false;
  parse_7z_listing(listing_output, entries, header_encrypted);
  if (header_encrypted) {
    job.error = "encrypted archives are not supported";
    log("[ERROR] " + job.error);
    return false;
  }
  for (const auto& entry : entries) {
    if (trim(entry.encrypted) == "+") {
      job.error = "encrypted archives are not supported";
      log("[ERROR] " + job.error);
      return false;
    }
    if (is_unsafe_archive_path(entry.path)) {
      job.error = "unsafe path in archive: " + entry.path;
      log("[ERROR] " + job.error);
      return false;
    }
  }

  const fs::path staging =
      from_utf8(job.output_dir) / from_utf8(".openrom-extract-" + unique_suffix());
  std::error_code ec;
  fs::create_directories(staging, ec);
  log("[7Z] Extracting " + basename(from_utf8(job.filepath)) + " -> " +
      job.output_dir);

  const ProcessResult extracted = run_process(
      seven_zip,
      {"x", "-y", "-bd", "-o" + to_utf8(staging), "--", job.filepath},
      [&](const std::string& line, bool /*is_stderr*/) {
        if (!trim(line).empty()) log("  " + trim(line));
      });
  if (!extracted.started || extracted.exit_code != 0) {
    job.error = "7-Zip extraction failed: " + trim(extracted.stderr_tail);
    log("[ERROR] " + job.error);
    fs::remove_all(staging, ec);
    return false;
  }

  const fs::path output = fs::weakly_canonical(from_utf8(job.output_dir));
  const std::string prefix =
      output.string() + std::string(1, static_cast<char>(fs::path::preferred_separator));
  std::vector<fs::path> files;
  for (const auto& item : fs::recursive_directory_iterator(staging, ec)) {
    if (ec) break;
    if (item.is_symlink()) {
      job.error = "archive contains a symbolic link: " + item.path().string();
      log("[ERROR] " + job.error);
      fs::remove_all(staging, ec);
      return false;
    }
    if (item.is_regular_file()) files.push_back(item.path());
  }
  for (const auto& file : files) {
    const fs::path relative = fs::relative(file, staging, ec);
    const fs::path destination = output / relative;
    const std::string destination_text = destination.string();
    if (destination_text != output.string() &&
        destination_text.rfind(prefix, 0) != 0) {
      job.error = "archive entry escapes the extraction directory: " +
                  file.string();
      log("[ERROR] " + job.error);
      fs::remove_all(staging, ec);
      return false;
    }
    fs::create_directories(destination.parent_path(), ec);
    if (fs::exists(destination, ec)) fs::remove(destination, ec);
    fs::rename(file, destination, ec);
    if (ec) {
      fs::copy_file(file, destination, fs::copy_options::overwrite_existing, ec);
      fs::remove(file, ec);
    }
  }
  fs::remove_all(staging, ec);
  update_progress(job, 100.0);
  return true;
}

void Compressor::delete_source(const std::string& path) {
  std::error_code ec;
  if (fs::is_regular_file(from_utf8(path), ec)) {
    fs::remove(from_utf8(path), ec);
    log("[CLEANUP] Deleted source file: " + path);
  } else if (fs::is_directory(from_utf8(path), ec)) {
    fs::remove_all(from_utf8(path), ec);
    log("[CLEANUP] Deleted source directory: " + path);
  }
}

}  // namespace openrom
