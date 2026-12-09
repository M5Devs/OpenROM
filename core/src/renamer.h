#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "nlohmann/json.hpp"

namespace openrom {

std::string safe_rom_filename(const std::string& name,
                              const std::string& fallback);

struct DatHeaderInfo {
  std::string name;
  std::string source;
  int game_count = 0;
  std::string url;
};

struct RomDatEntry {
  std::string name;
  std::string description;
  std::string rom_name;
  int64_t size = 0;
  std::string md5;
  std::string sha1;
  std::string crc;
  std::string source;
};

struct RomScanResult {
  std::string filepath;
  std::string filename;
  std::string crc32;
  bool matched = false;
  std::string canonical_name;
  std::string rom_name;
  std::string dat_source;
  std::string error;
  std::string suggested_filename() const;
};

struct RenameResult {
  std::string original_path;
  std::string new_path;
  bool success = false;
  std::string error;
};

bool read_dat_header(const std::string& dat_path, DatHeaderInfo& out,
                     std::string& error);
bool load_dat_index(const std::string& dat_path,
                    std::map<std::string, RomDatEntry>& index,
                    std::string& error);
bool import_dat(const std::string& dat_path, nlohmann::json& out,
                std::string& error);
bool scan_folder(
    const std::string& folder, const std::vector<std::string>& dat_paths,
    std::vector<RomScanResult>& results, std::string& error,
    const std::function<void(const std::string&, double)>& on_progress =
        nullptr,
    const std::function<void(const RomScanResult&)>& on_result = nullptr);
std::vector<RenameResult> rename_roms(
    const std::vector<RomScanResult>& results, bool dry_run = true,
    const std::function<void(const RenameResult&)>& on_renamed = nullptr);

struct OneGOneRFileResult {
  std::string original_path;
  std::string filename;
  std::string clean_title;
  bool is_winner = false;
  std::string destination_path;
  std::string reason;
  nlohmann::json to_json() const;
};

struct OneGOneRSummary {
  int total_files = 0;
  int kept_count = 0;
  int moved_count = 0;
  std::vector<OneGOneRFileResult> results;
  nlohmann::json to_json() const;
};

bool is_companion_file(const std::string& filepath);
std::string extract_clean_title(const std::string& filename);
bool filter_1g1r(const std::string& folder_path,
                 const std::vector<std::string>& region_priority,
                 bool dry_run, bool move_duplicates, OneGOneRSummary& summary,
                 std::string& error);

}  // namespace openrom
