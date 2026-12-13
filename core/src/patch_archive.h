#pragma once

#include <string>
#include <vector>

#include "tools.h"

namespace openrom {

// True for ".zip" / ".7z" (case-insensitive).
bool is_archive_path(const std::string& path);
bool is_zip_path(const std::string& path);
bool is_7z_path(const std::string& path);

// Creates a unique temporary directory under `base_dir` (or the system temp
// directory when empty). Returns an empty string on failure.
std::string create_temp_directory(const std::string& base_dir,
                                  const std::string& prefix);

// Extracts a .zip (miniz, Zip-Slip safe) or .7z (staged via 7-Zip) archive
// into dest_dir, which is created when missing.
bool extract_archive_safe(const std::string& archive_path,
                          const std::string& dest_dir, std::string& error,
                          ToolResolver* resolver = nullptr);

// Packs every regular file under src_dir into archive_path (.zip via miniz,
// .7z via 7-Zip). The archive is written to a temporary file and renamed into
// place so a failed run never truncates the destination.
bool pack_directory_to_archive(const std::string& src_dir,
                               const std::string& archive_path,
                               std::string& error,
                               ToolResolver* resolver = nullptr);

// Picks the most likely ROM file inside an extracted tree: the largest regular
// file that is not itself a patch or metadata file. Returns empty if none.
std::string find_rom_in_directory(const std::string& root);

// Returns the supported patch files found inside an extracted tree, sorted by
// path (so a .zip patch bundle can drive a deterministic chain).
std::vector<std::string> find_patches_in_directory(const std::string& root);

}  // namespace openrom
