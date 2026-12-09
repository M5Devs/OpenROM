#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "nlohmann/json.hpp"
#include "zip.h"

namespace openrom {

struct MameRom {
  std::string name;
  int64_t size = 0;
  std::string crc;
  std::string sha1;
  std::optional<std::string> merge;
  std::optional<std::string> region;
  nlohmann::json to_json() const;
};

struct MameDisk {
  std::string name;
  std::string sha1;
  std::optional<std::string> merge;
  nlohmann::json to_json() const;
};

struct MameMachine {
  std::string name;
  std::string description;
  std::optional<std::string> clone_of;
  std::optional<std::string> rom_of;
  bool is_bios = false;
  bool is_device = false;
  std::vector<MameRom> roms;
  std::vector<MameDisk> disks;
  bool is_clone() const { return clone_of && !clone_of->empty(); }
  nlohmann::json to_json() const;
};

struct MameDat {
  std::string name;
  std::string description;
  std::string version;
  std::vector<MameMachine> machines;
  std::unordered_map<std::string, size_t> by_name;
  const MameMachine* find(const std::string& name) const;
  nlohmann::json to_json() const;
};

bool parse_mame_dat(const std::string& dat_path, MameDat& out,
                    std::string& error,
                    const std::function<void(int)>& on_progress = nullptr);

enum class MameAuditStatus {
  Complete, MissingBios, MissingParent, Incomplete, MissingChd, Missing, Error
};
std::string mame_status_slug(MameAuditStatus status);
std::string mame_status_label(MameAuditStatus status);

struct MameMissingEntry {
  std::string kind;
  std::string name;
  int64_t expected_size = 0;
  std::string expected_crc;
  std::string reason = "missing";
  std::string actual_crc;
  std::string actual_sha1;
  std::optional<std::string> from_set;
  nlohmann::json to_json() const;
};

struct MameAuditOptions {
  bool verify_crc = true;
  bool report_missing_sets = true;
  bool only_present_sets = false;
  bool include_bios_sets = false;
};

struct MameAuditResult {
  std::string name;
  std::string description;
  MameAuditStatus status = MameAuditStatus::Complete;
  std::string detail;
  std::vector<MameMissingEntry> missing_roms;
  std::vector<MameMissingEntry> missing_disks;
  std::vector<std::string> missing_bios;
  std::vector<std::string> missing_parents;
  int roms_checked = 0;
  int roms_present = 0;
  int disks_checked = 0;
  int disks_present = 0;
  bool is_clone = false;
  bool is_bios = false;
  nlohmann::json to_json() const;
};

struct MameAuditReport {
  std::string dat_name;
  std::string folder;
  std::vector<MameAuditResult> results;
  int skipped_devices = 0;
  std::string generated_at;
  int total() const { return static_cast<int>(results.size()); }
  int count_of(MameAuditStatus status) const;
  int complete_count() const;
  int missing_bios_count() const;
  int missing_parent_count() const;
  int incomplete_count() const;
  int missing_chd_count() const;
  int missing_count() const;
  int error_count() const;
  double health_percent() const;
  nlohmann::json to_json() const;
};

class MameAuditor {
 public:
  MameAuditor(const MameDat& dat, MameAuditOptions options = {});
  void index_folder(const std::string& folder);
  MameAuditResult audit_machine(const MameMachine& machine);
  void audit(const std::string& folder, MameAuditReport& report,
             const std::function<void(int, int)>& on_progress = nullptr);
  void dispose();
 private:
  const std::string* zip_path_for(const std::string& slug) const;
  const std::vector<ZipEntryMeta>* entries_for(const std::string& slug);
  std::string find_chd(const std::string& machine,
                       const std::string& disk) const;
  bool bios_set_complete(const std::string& slug);
  static const ZipEntryMeta* find_entry(const std::vector<ZipEntryMeta>& entries,
                                        const std::string& rom_name);
  bool entry_matches(const ZipEntryMeta& entry, const MameRom& rom) const;
  const MameDat& dat_;
  MameAuditOptions options_;
  std::map<std::string, std::string> zip_by_slug_lower_;
  std::map<std::string, std::string> chd_by_path_lower_;
  std::map<std::string, std::string> chd_by_base_lower_;
  std::map<std::string, std::vector<ZipEntryMeta>> zip_cache_;
};

bool audit_mame_collection(
    const std::string& dat_path, const std::string& folder,
    const MameAuditOptions& options, MameAuditReport& report, std::string& error,
    const std::function<void(const std::string&, int, int)>& on_progress =
        nullptr);

std::vector<ZipEntryMeta> read_zip_entries(const std::string& zip_path);
std::string read_chd_sha1(const std::string& chd_path);

}  // namespace openrom
