#pragma once

#include <string>

#include "tools.h"

namespace openrom {

struct DcpResult {
  bool success = false;
  int files_patched = 0;
  int xdelta_applied = 0;
  bool ipbin_replaced = false;
  std::string error;
};

DcpResult dcp_build(const std::string& original_dir,
                    const std::string& modified_dir,
                    const std::string& output_path, bool use_xdelta,
                    ToolResolver* resolver = nullptr);

DcpResult dcp_apply(const std::string& dcp_path, const std::string& disc_dir,
                    const std::string& output_dir, bool ignore_checksum = false,
                    ToolResolver* resolver = nullptr);

}  // namespace openrom
