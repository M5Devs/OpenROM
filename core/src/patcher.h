#pragma once

#include <string>
#include <vector>

#include "tools.h"

namespace openrom {

struct PatchCheck {
  std::string label;
  bool skipped = false;
};

struct PatchReport {
  std::string format;
  std::vector<PatchCheck> checks;
};

struct PatchResult {
  bool success = false;
  PatchReport report;
  std::string error;
};

bool is_supported_patch(const std::string& path);
std::string patch_format_for_path(const std::string& path);

PatchResult apply_patch(const std::string& patch_path, const std::string& rom_path,
                        const std::string& output_path,
                        bool ignore_checksum = false,
                        ToolResolver* resolver = nullptr);

// Options controlling a sequential multi-patch (patch chain) run.
struct PatchChainOptions {
  bool ignore_checksum = false;
  bool overwrite = false;      // write the result back over the source ROM
  bool fix_checksum = false;   // rewrite the ROM checksum after patching
  std::string header_mode;     // "", "auto", "strip", "add:smc|ines|fds|lnx"
  std::string checksum_system; // optional system hint for checksum fixing
};

struct PatchChainResult {
  bool success = false;
  std::string format;                 // format of the last applied patch
  std::string output_path;            // final written path
  std::vector<std::string> steps;     // applied formats, in order
  std::string error;
};

// Applies `patch_paths` sequentially onto `rom_path` and writes a single output
// (or overwrites the source when `overwrite` is set). Header handling and
// checksum fixing are applied around the chain.
PatchChainResult patch_chain(const std::string& rom_path,
                             const std::vector<std::string>& patch_paths,
                             const std::string& output_path,
                             const PatchChainOptions& options,
                             ToolResolver* resolver = nullptr);

// Computes an output path for a patched ROM. `mode` is one of:
//   "suffix"  -> "<rom stem>_patched<ext>" (default)
//   "patched" -> "<rom stem> (patched)<ext>"
//   "patch"   -> "<patch stem><ext>"
// The result is placed in the ROM's directory.
std::string patch_output_path(const std::string& rom_path,
                              const std::string& patch_path,
                              const std::string& mode);

}  // namespace openrom
