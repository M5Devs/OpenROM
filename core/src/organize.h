#pragma once

#include <string>
#include <vector>

namespace openrom {

// A single organized ROM entry: source file + destination frontend folder.
struct OrganizedRom {
  std::string source_path;
  std::string detected_platform;
  std::string frontend_system;  // frontend-specific folder name
  std::string destination_path;
};

// Result of organizing a folder under a given frontend preset.
struct OrganizeResult {
  std::string frontend;
  std::string source_folder;
  std::string output_root;
  bool dry_run = false;
  std::vector<OrganizedRom> planned;
  int organized = 0;
  int skipped = 0;
  std::string error;
};

// Frontend presets mapping detected platforms to canonical folder names.
// Returns the frontend-specific system folder for a detected platform,
// or empty when the platform is not supported by that frontend.
std::string frontend_system_folder(const std::string& frontend,
                                   const std::string& platform);

// List all supported frontend preset names.
std::vector<std::string> list_frontend_presets();

// Organize (or preview) every supported ROM in `source_folder` under the
// given frontend's folder structure beneath `output_root`.
OrganizeResult organize_folder(const std::string& frontend,
                               const std::string& source_folder,
                               const std::string& output_root, bool dry_run);

}  // namespace openrom
