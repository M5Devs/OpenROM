#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace openrom {

struct SyncOptions {
  std::string source_folder;
  std::string target_folder;
  std::string frontend;  // empty = flat target
  std::string preset;    // empty = auto
  bool prefer_retroachievements = false;
  std::vector<std::string> preferred_paths;
  bool verify_after = false;
  bool delete_source = false;
  bool dry_run = false;
};

struct SyncItem {
  std::string source_path;
  std::string destination_path;
  std::string platform;
  std::string format;
  std::string action;  // convert, copy, skip
  std::string reason;
  int64_t source_bytes = 0;
  int64_t estimated_bytes = 0;
  bool m3u = false;
  std::string error;
};

struct SyncResult {
  bool success = false;
  std::string error;
  std::string source_folder;
  std::string target_folder;
  std::string frontend;
  uint64_t free_bytes = 0;
  uint64_t total_bytes = 0;
  int64_t estimated_bytes = 0;
  int64_t required_bytes = 0;
  bool enough_space = true;
  int scanned = 0;
  int skipped = 0;
  int converted = 0;
  int copied = 0;
  int failed = 0;
  std::vector<SyncItem> items;
  std::vector<std::string> logs;
};

SyncResult sync_handheld(const SyncOptions& options);
std::string sync_result_json(const SyncResult& result);

}  // namespace openrom
