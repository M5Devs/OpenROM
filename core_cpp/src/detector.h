#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace openrom {

struct FileInfo {
  std::string format;
  std::string platform;
  int64_t size_bytes = 0;
  std::string size_str;
  bool needs_ecm_decode = false;
  std::optional<std::string> paired_cue;
  std::optional<std::string> paired_bin;
  std::optional<std::string> chd_type;
  std::vector<std::string> valid_targets;
  std::string badge_color;
  std::optional<std::string> filepath;
  std::optional<std::string> filename;
};

const std::map<std::string, std::string>& supported_input();
const std::map<std::string, std::string>& platform_map();
const std::map<std::string, std::string>& format_colors();
const std::map<std::string, std::vector<std::string>>& conversion_map();
const std::map<std::string, std::string>& command_templates();

std::string get_extension(const std::string& filename);
std::string get_output_name(const std::string& input, const std::string& new_ext);
std::string get_badge_color(const std::string& fmt);
std::vector<std::string> get_valid_targets(const std::string& fmt);
std::string get_command_preview(const std::string& fmt, const std::string& target,
                                const std::string& filename);

bool detect_file(const std::string& path, FileInfo& out, std::string& error);
std::vector<FileInfo> detect_folder(const std::string& folder, std::string& error);
std::string detect_file_json(const std::string& path);
std::string detect_folder_json(const std::string& folder);
std::string file_info_json(const FileInfo& info);

}  // namespace openrom
