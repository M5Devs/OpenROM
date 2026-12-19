#pragma once

#include <string>
#include <vector>

namespace openrom {

struct EmulatorPreset {
  std::string id;
  std::string label;
  std::string description;
  std::string target_format;  // "AUTO" for per-console presets
  std::string compression;
  std::string media;  // "cd", "dvd" or empty
  std::string frontend;
  bool auto_m3u = false;
  bool per_console = false;
};

struct PresetPlan {
  bool known = false;
  std::string preset;
  std::string target_format;  // empty or "COPY" means keep the source
  std::string compression;
  std::string media;
  std::string frontend;
  std::string explanation;
  bool auto_m3u = false;
  bool copy_original = false;
};

std::vector<EmulatorPreset> list_emulator_presets();
const EmulatorPreset* find_emulator_preset(const std::string& id);
PresetPlan plan_emulator_preset(const std::string& id,
                                const std::string& platform,
                                const std::string& input_format,
                                int disc_count);

std::string emulator_presets_json();
std::string preset_plan_json(const std::string& id, const std::string& platform,
                             const std::string& input_format, int disc_count);

}  // namespace openrom
