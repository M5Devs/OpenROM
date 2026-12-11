#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace openrom {

struct CueIndex {
  int number = 0;
  std::string msf;
};

struct CueTrack {
  int track_number = 0;
  std::string mode;
  std::string file;
  std::string rel_file;
  std::vector<CueIndex> indexes;
};

std::vector<CueTrack> parse_cue(const std::string& cue_path);

struct BinMergeResult {
  std::string merged_bin_path;
  std::string merged_cue_path;
};

BinMergeResult merge_bins(const std::string& cue_path, const std::string& output_dir,
                          void (*callback)(double, void*), void* user_data);

std::string detect_bin_mode(const std::string& bin_path);
std::string generate_cue(const std::string& bin_path, const std::string& output_dir);

struct HeaderInfo {
  std::string system;
  int header_size = 0;
  bool has_header = false;
  std::string confidence;
};

std::optional<HeaderInfo> detect_header(const std::string& path);
std::string remove_header(const std::string& path, const std::string& output_dir,
                          bool backup);

}  // namespace openrom
