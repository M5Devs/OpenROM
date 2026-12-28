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
std::string generate_m3u(const std::vector<std::string>& disc_paths,
                         const std::string& output_dir, bool relative_paths);

struct HeaderInfo {
  std::string system;
  int header_size = 0;
  bool has_header = false;
  std::string confidence;
};

std::optional<HeaderInfo> detect_header(const std::string& path);
std::string remove_header(const std::string& path, const std::string& output_dir,
                          bool backup);

// Prepends a copier/emulator header to a ROM. `header_type` is one of
// "smc" (512-byte SNES copier), "ines" (16-byte iNES), "fds" (16-byte fwNES),
// or "lnx" (64-byte LNX). Returns the path to the produced file.
std::string add_header(const std::string& path, const std::string& output_dir,
                       const std::string& header_type, bool backup);

// ── Nintendo DS trim / untrim ──────────────────────────────────────────
// Reads the ROM-size field at NDS header offset 0x10C and strips trailing
// 0xFF/0x00 padding (trim), or restores padding up to the original cart size
// (untrim). Returns the path to the produced file.
struct NdsTrimResult {
  std::string output_path;
  int64_t original_size = 0;
  int64_t trimmed_size = 0;
  bool was_trimmed = false;
  std::string error;
};
NdsTrimResult trim_nds(const std::string& path, const std::string& output_dir,
                       bool untrim);

}  // namespace openrom
