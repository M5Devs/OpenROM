#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace openrom {

struct ZipEntry {
  std::string name;
  bool is_dir = false;
  bool is_symlink = false;
  std::vector<uint8_t> data;
};

struct ZipEntryMeta {
  std::string name;
  uint32_t crc = 0;
  uint64_t size = 0;
  bool is_dir = false;
  bool is_symlink = false;
};

bool is_safe_zip_path(const std::string& name);

bool zip_create(const std::string& path,
                const std::vector<ZipEntry>& entries, std::string& error);

bool zip_list(const std::string& path, std::vector<ZipEntry>& entries,
              std::string& error);

bool zip_list_meta(const std::string& path, std::vector<ZipEntryMeta>& entries,
                   std::string& error);

bool zip_extract_to_dir(
    const std::string& archive, const std::string& output_dir,
    std::string& error,
    const std::function<void(size_t, size_t)>& progress = nullptr);

}  // namespace openrom
