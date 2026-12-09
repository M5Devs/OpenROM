#pragma once

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "converter.h"

namespace openrom {

struct WatchFolderOptions {
  std::string input_dir;
  std::string output_dir;
  std::string target_format = "CHD";
  std::string compression = "Normal";
  bool verify = false;
  bool delete_source = false;
  std::string audio_codec = "flac";
  bool simd = false;
  int settle_seconds = 3;
  int poll_interval_ms = 500;
};

class WatchFolderDaemon {
 public:
  using SizeProbe = std::function<std::optional<int64_t>(const std::string&)>;
  using Sleeper = std::function<void(int milliseconds)>;
  using ConvertFn = std::function<bool(ConversionJob&)>;
  using LogCallback = std::function<void(const std::string&)>;
  using ProgressCallback = std::function<void(const std::string&, double)>;
  using DoneCallback = std::function<void(const std::string&, bool,
                                          const std::string&)>;

  explicit WatchFolderDaemon(WatchFolderOptions options,
                             ConvertFn convert = nullptr);
  ~WatchFolderDaemon();

  void set_callbacks(LogCallback on_log, ProgressCallback on_progress = nullptr,
                     DoneCallback on_done = nullptr);
  void set_size_probe(SizeProbe probe);
  void set_sleeper(Sleeper sleeper);

  std::optional<int64_t> await_stable(const std::string& path);
  bool handle_file(const std::string& path);
  void sweep_existing();
  void start();
  void stop();
  bool is_running() const { return !stopped_.load(); }

 private:
  void log(const std::string& message);

  WatchFolderOptions options_;
  ConvertFn convert_;
  std::unique_ptr<Converter> owned_converter_;
  SizeProbe size_probe_;
  Sleeper sleeper_;
  LogCallback on_log_;
  ProgressCallback on_progress_;
  DoneCallback on_done_;
  std::set<std::string> seen_;
  std::set<std::string> in_flight_;
  std::atomic<bool> stopped_{false};
};

}  // namespace openrom
