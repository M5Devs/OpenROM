#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace openrom {

struct ChecksumFixResult {
  bool fixed = false;    // a checksum was rewritten (or was already correct)
  bool changed = false;  // bytes were actually modified
  std::string system;    // normalized system label (SNES, GB, MD, N64, GBA, SMS, GG)
  std::string error;     // populated on failure
};

// Normalizes a user/CLI system hint into a canonical label. Accepts values such
// as "snes", "lorom", "hirom", "gb", "gbc", "md", "genesis", "n64", "gba",
// "sms", "gg". Returns an empty string for an unknown hint.
std::string normalize_checksum_system(const std::string& hint);

// Auto-detects the ROM system from its contents (returns an empty string when
// it cannot be determined).
std::string detect_checksum_system(const std::vector<uint8_t>& rom,
                                   const std::string& extension_hint);

// Rewrites the internal checksum of an in-memory ROM. When system_hint is empty
// the system is auto-detected. On success `system` holds the detected label and
// `changed` reports whether any bytes were modified.
ChecksumFixResult fix_checksum_bytes(std::vector<uint8_t>& rom,
                                     const std::string& system_hint);

// File wrapper: reads the ROM, fixes its checksum and writes the result to
// `output_dir` (or back to the source path when `output_dir` is empty). A
// `.bak` copy is created when `backup` is true and the file is overwritten in
// place.
ChecksumFixResult fix_checksum_file(const std::string& path,
                                    const std::string& output_dir,
                                    const std::string& system_hint,
                                    bool backup);

}  // namespace openrom
