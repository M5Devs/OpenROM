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

struct IpbinInfo {
  std::string hardware_id;
  std::string maker_id;
  std::string product_number;
  std::string product_version;
  std::string release_date;
  std::string boot_filename;
  std::string software_type;
  std::string region_code;
  std::string peripherals;
  std::string product_name;
  std::string product_name_2;
  std::vector<std::string> regions;
  std::vector<uint8_t> raw;
};

IpbinInfo read_ipbin(const std::string& path);
void write_ipbin(const IpbinInfo& info, const std::string& output_path);
void set_region_free(IpbinInfo& info);
void set_vga_enabled(IpbinInfo& info);

struct GdiTrack {
  int number = 0;
  int lba = 0;
  int track_type = 0;
  int sector_size = 0;
  std::string filename;
  int64_t filesize = 0;
};

std::vector<GdiTrack> parse_gdi(const std::string& gdi_path);
std::vector<uint8_t> extract_ipbin_from_gdi(const std::string& gdi_path);
std::string gdi_json(const std::string& gdi_path);

}  // namespace openrom
