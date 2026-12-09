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

}  // namespace openrom
