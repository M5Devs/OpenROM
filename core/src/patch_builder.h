#pragma once

#include <cstdint>
#include <string>

#include "tools.h"

namespace openrom {

struct PatchBuildOptions {
  std::string description = "Created with OpenROM";
  int image_type = 0;  // PPF3: 0 = CD, 1 = DVD
  bool write_manifest = true;
};

struct PatchBuildResult {
  bool success = false;
  std::string format;
  std::string output_path;
  std::string manifest_path;
  int64_t output_size = 0;
  std::string error;
};

using PatchBuildProgress = void (*)(double percent, void* user_data);

std::string normalize_patch_build_format(const std::string& format);
std::string patch_build_format_name(const std::string& format);

bool build_patch(const std::string& original_path,
                 const std::string& modified_path,
                 const std::string& output_path, const std::string& format,
                 const PatchBuildOptions& options, PatchBuildResult& out,
                 PatchBuildProgress progress = nullptr,
                 void* user_data = nullptr, ToolResolver* resolver = nullptr);

bool validate_patch_manifest(const std::string& patch_path,
                             const std::string& rom_path, std::string& error);

}  // namespace openrom
