#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "tools.h"

namespace openrom {

struct CompressionJob {
  std::string filepath;
  std::string output_dir;
  std::string format = "zip";
  std::string level = "normal";
  bool delete_source = false;
  std::string status = "Queued";
  double progress = 0.0;
  std::string error;
};

class Compressor {
 public:
  using LogCallback = std::function<void(const std::string&)>;
  using ProgressCallback = std::function<void(CompressionJob&, double)>;

  explicit Compressor(ToolResolver* resolver = nullptr, LogCallback log = nullptr,
                      ProgressCallback progress = nullptr);

  bool compress(CompressionJob& job);
  bool extract(CompressionJob& job);

  static bool is_already_compressed(const std::string& path);
  static const char* seven_zip_not_found_message();

 private:
  bool compress_zip(CompressionJob& job);
  bool extract_zip(CompressionJob& job);
  bool compress_7z(CompressionJob& job);
  bool extract_7z(CompressionJob& job);
  void delete_source(const std::string& path);
  void log(const std::string& message);
  void update_progress(CompressionJob& job, double percent);

  ToolResolver* resolver_;
  std::unique_ptr<ToolResolver> owned_resolver_;
  LogCallback log_callback_;
  ProgressCallback progress_callback_;
};

}  // namespace openrom
