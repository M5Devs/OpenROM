#include "watch_folder.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#ifdef _WIN32
#include <process.h>
#endif
#include <thread>
#include <vector>

#include "common.h"
#include "detector.h"

namespace openrom {
namespace {

std::string basename_of(const std::string& path) {
  return fs::path(from_utf8(path)).filename().string();
}

std::optional<int64_t> default_size_probe(const std::string& path) {
  std::error_code ec;
  const fs::path file = from_utf8(path);
  if (!fs::is_regular_file(file, ec)) return std::nullopt;
  const auto size = fs::file_size(file, ec);
  if (ec) return std::nullopt;
  return static_cast<int64_t>(size);
}

void default_sleeper(int milliseconds) {
  std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

bool same_directory(const fs::path& a, const fs::path& b) {
  std::error_code ec;
  const fs::path ca = fs::weakly_canonical(a, ec);
  if (ec) return false;
  const fs::path cb = fs::weakly_canonical(b, ec);
  if (ec) return false;
  return ca == cb;
}

}  // namespace

WatchFolderDaemon::WatchFolderDaemon(WatchFolderOptions options,
                                     ConvertFn convert)
    : options_(std::move(options)),
      convert_(std::move(convert)),
      size_probe_(default_size_probe),
      sleeper_(default_sleeper) {
  if (!convert_) {
    owned_converter_ = std::make_unique<Converter>();
    convert_ = [this](ConversionJob& job) {
      return owned_converter_->convert(job);
    };
  }
}

WatchFolderDaemon::~WatchFolderDaemon() { stop(); }

void WatchFolderDaemon::set_callbacks(LogCallback on_log,
                                      ProgressCallback on_progress,
                                      DoneCallback on_done) {
  on_log_ = std::move(on_log);
  on_progress_ = std::move(on_progress);
  on_done_ = std::move(on_done);
}

void WatchFolderDaemon::set_size_probe(SizeProbe probe) {
  if (probe) size_probe_ = std::move(probe);
}

void WatchFolderDaemon::set_sleeper(Sleeper sleeper) {
  if (sleeper) sleeper_ = std::move(sleeper);
}

void WatchFolderDaemon::log(const std::string& message) {
  if (on_log_) on_log_(message);
  else std::cout << message << "\n";
}

std::optional<int64_t> WatchFolderDaemon::await_stable(
    const std::string& path) {
  const int interval = std::max(options_.poll_interval_ms, 1);
  const int required = std::max(
      1, static_cast<int>((options_.settle_seconds * 1000.0 / interval) + 0.999));
  std::optional<int64_t> last_size;
  int stable_checks = 0;
  while (!stopped_.load()) {
    const auto size = size_probe_(path);
    if (!size) return std::nullopt;
    if (last_size && *size == *last_size) {
      ++stable_checks;
      if (stable_checks >= required) return size;
    } else {
      last_size = size;
      stable_checks = 0;
    }
    sleeper_(interval);
  }
  return std::nullopt;
}

bool WatchFolderDaemon::handle_file(const std::string& path) {
  if (seen_.count(path) || in_flight_.count(path)) return false;
  const std::string name = basename_of(path);
  std::string ext = lower_ascii(get_extension(name));
  if (ext.empty()) {
    log("[SKIP] Unsupported format: " + name);
    return false;
  }
  if (ext[0] != '.') ext = "." + ext;
  if (supported_input().find(ext) == supported_input().end()) {
    log("[SKIP] Unsupported format: " + name);
    return false;
  }
  if (same_directory(from_utf8(path).parent_path(),
                     from_utf8(options_.output_dir))) {
    log("[SKIP] File is in the output folder: " + name);
    return false;
  }

  in_flight_.insert(path);
  log("[WAIT] " + name + " — waiting for writes to settle…");
  std::optional<int64_t> size;
  try {
    size = await_stable(path);
    if (!size) {
      log("[SKIP] " + name + " disappeared before it settled.");
      in_flight_.erase(path);
      return false;
    }

    log("[NEW] " + name + " (" + std::to_string(*size) +
        " bytes) — converting to " + options_.target_format);
    ConversionJob job;
    job.filepath = path;
    job.output_dir = options_.output_dir;
    job.target_format = options_.target_format;
    job.compression = options_.compression;
    job.verify = options_.verify;
    job.audio_codec = options_.audio_codec;
    job.simd = options_.simd;
    const bool ok = convert_(job);
    seen_.insert(path);

    if (ok && options_.delete_source) {
      std::error_code ec;
      if (fs::exists(from_utf8(path), ec)) {
        fs::remove(from_utf8(path), ec);
        if (!ec) log("[DELETE] Removed source: " + name);
        else log("[WARN] Could not delete source: " + ec.message());
      }
    }
    if (on_done_) on_done_(path, ok, job.error);
    in_flight_.erase(path);
    return ok;
  } catch (const std::exception& e) {
    log("[ERROR] " + name + ": " + e.what());
    in_flight_.erase(path);
    return false;
  }
}

void WatchFolderDaemon::sweep_existing() {
  std::error_code ec;
  const fs::path dir = from_utf8(options_.input_dir);
  if (!fs::is_directory(dir, ec)) return;
  std::vector<std::string> files;
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (ec) break;
    if (entry.is_regular_file(ec)) files.push_back(to_utf8(entry.path()));
  }
  std::sort(files.begin(), files.end());
  for (const auto& file : files) {
    if (stopped_.load()) return;
    handle_file(file);
  }
}

void WatchFolderDaemon::start() {
  stopped_.store(false);
  std::error_code ec;
  fs::create_directories(from_utf8(options_.input_dir), ec);
  fs::create_directories(from_utf8(options_.output_dir), ec);
  log("[WATCH] Watching " + options_.input_dir + " -> " + options_.output_dir +
      " (" + options_.target_format + ")");
  sweep_existing();
  if (stopped_.load()) return;

  while (!stopped_.load()) {
    std::vector<std::string> files;
    for (const auto& entry : fs::directory_iterator(
             from_utf8(options_.input_dir), ec)) {
      if (ec) break;
      if (!entry.is_regular_file(ec)) continue;
      const std::string path = to_utf8(entry.path());
      if (!seen_.count(path) && !in_flight_.count(path)) files.push_back(path);
    }
    std::sort(files.begin(), files.end());
    for (const auto& file : files) {
      if (stopped_.load()) break;
      handle_file(file);
    }
    if (!stopped_.load()) sleeper_(std::max(options_.poll_interval_ms, 1));
  }
}

void WatchFolderDaemon::stop() { stopped_.store(true); }

}  // namespace openrom
