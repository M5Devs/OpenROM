#pragma once

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "tools.h"

namespace openrom {

struct ConversionJob {
  std::string filepath;
  std::string output_dir;
  std::string target_format;
  std::string compression = "Normal";
  bool verify = false;       // verify the produced output (chdman/nintool verify)
  bool verify_after = false; // verify then, if ok, delete the source files
  bool delete_source = false;
  bool simd = false;
  std::string force_platform;
  std::string media;
  std::string audio_codec;
  std::string status = "Queued";
  double progress = 0.0;
  std::string error;
  std::vector<std::string> log_lines;
  std::vector<std::string> temp_files;
  std::vector<std::string> output_paths;
  int64_t original_size = 0;
  int64_t output_size = 0;
};

struct BatchStats {
  int jobs_completed = 0;
  int64_t total_original_bytes = 0;
  int64_t total_output_bytes = 0;
  int64_t bytes_saved() const { return total_original_bytes - total_output_bytes; }
  double saved_percentage() const {
    return total_original_bytes <= 0
               ? 0.0
               : static_cast<double>(bytes_saved()) /
                     static_cast<double>(total_original_bytes) * 100.0;
  }
};

std::vector<std::string> clean_command_args(const std::vector<std::string>& args);
std::vector<std::string> split_command_args(const std::string& command_line);

class Converter {
 public:
  using LogCallback = std::function<void(const std::string&)>;
  using ProgressCallback = std::function<void(ConversionJob&, double)>;

  explicit Converter(ToolResolver* resolver = nullptr, LogCallback log = nullptr,
                     ProgressCallback progress = nullptr);

  bool convert(ConversionJob& job);
  void stop();

 private:
  bool dispatch(ConversionJob& job);
  bool to_chd(ConversionJob& job, const std::string& src,
              const struct FileInfo& info);
  bool from_chd(ConversionJob& job, const std::string& src,
                const struct FileInfo& info);
  bool to_cso(ConversionJob& job, const std::string& src);
  bool cso_to_iso(ConversionJob& job, const std::string& src);
  bool to_ecm(ConversionJob& job, const std::string& src);
  bool from_ecm(ConversionJob& job, const std::string& src,
                const std::string& target);
  bool to_nintool(ConversionJob& job, const std::string& src,
                  const std::string& target);
  bool from_nintool(ConversionJob& job, const std::string& src);
  bool run_command(ConversionJob& job, std::vector<std::string> args);
  bool verify_output(ConversionJob& job);
  bool verify_cso(ConversionJob& job, const std::string& output);
  bool delete_source_files(ConversionJob& job);
  std::string out_path(ConversionJob& job, const std::string& src,
                       const std::string& extension);
  std::string auto_cue(ConversionJob& job, const std::string& bin_path);
  void log(ConversionJob& job, const std::string& message);
  void cleanup(ConversionJob& job);
  int64_t measure_outputs(const ConversionJob& job) const;

  ToolResolver* resolver_;
  std::unique_ptr<ToolResolver> owned_resolver_;
  LogCallback log_callback_;
  ProgressCallback progress_callback_;
  std::atomic<bool> stopped_{false};
};

}  // namespace openrom
