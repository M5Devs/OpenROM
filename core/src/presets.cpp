#include "presets.h"

#include <sstream>

#include "common.h"

namespace openrom {
namespace {

bool platform_has(const std::string& platform,
                  std::initializer_list<const char*> keys) {
  const std::string p = lower_ascii(platform);
  for (const char* key : keys) {
    if (p.find(lower_ascii(key)) != std::string::npos) return true;
  }
  return false;
}

bool is_ps1(const std::string& platform) {
  return platform_has(platform, {"playstation", "ps1", "psx"}) &&
         !platform_has(platform, {"ps2", "psp", "playstation 2",
                                 "playstation portable"});
}

PresetPlan auto_plan(const std::string& platform,
                     const std::string& input_format) {
  PresetPlan plan;
  plan.known = true;
  plan.preset = "auto";
  const std::string format = upper_ascii(input_format);
  if (format == "CUE" || format == "GDI" || format == "CCD") {
    plan.target_format = "CHD";
    plan.media = "cd";
    plan.explanation =
        "CD image container: CHD in CD mode (keeps the disc set together).";
    return plan;
  }
  if (platform_has(platform, {"ps2", "playstation 2"})) {
    plan.target_format = "CHD";
    plan.media = "dvd";
    plan.explanation = "PlayStation 2: CHD in DVD mode.";
  } else if (is_ps1(platform)) {
    plan.target_format = "CHD";
    plan.media = "cd";
    plan.auto_m3u = true;
    plan.explanation = "PlayStation: CHD in CD mode; multi-disc games get an M3U.";
  } else if (platform_has(platform, {"psp", "playstation portable"})) {
    plan.target_format = "CSO";
    plan.explanation = "PSP: CSO with 2048-byte blocks for PPSSPP and Adrenaline.";
  } else if (platform_has(platform, {"gamecube", "wii"}) &&
             !platform_has(platform, {"wii u"})) {
    plan.target_format = "RVZ";
    plan.compression = "zstd:5";
    plan.explanation = "GameCube / Wii: RVZ with zstd:5 for Dolphin.";
  } else if (platform_has(platform, {"dreamcast", "saturn", "sega cd",
                                     "mega-cd", "pc-engine", "turbografx",
                                     "neo geo", "3do", "cd-i"})) {
    plan.target_format = "CHD";
    plan.media = "cd";
    plan.explanation = "CD-based console: CHD in CD mode.";
  } else if (platform_has(platform, {"xbox"})) {
    plan.target_format = "CHD";
    plan.media = "dvd";
    plan.explanation = "Xbox: CHD in DVD mode.";
  } else {
    plan.copy_original = true;
    plan.explanation = "No conversion recommended; the original file is copied.";
  }
  return plan;
}

const std::vector<EmulatorPreset>& presets() {
  static const std::vector<EmulatorPreset> value = {
      {"pcsx2", "PCSX2 (PS2)",
       "PS2 disc images as CHD in DVD mode.",
       "CHD", "Normal", "dvd", "", false, false},
      {"duckstation", "DuckStation (PS1)",
       "PS1 disc images as CHD in CD mode, with an M3U for multi-disc games.",
       "CHD", "Normal", "cd", "", true, false},
      {"ppsspp", "PPSSPP / PS Vita Adrenaline (PSP)",
       "PSP ISOs as CSO with 2048-byte blocks.",
       "CSO", "Normal", "", "", false, false},
      {"dolphin", "Dolphin (GameCube / Wii)",
       "GameCube and Wii images as RVZ (zstd:5).",
       "RVZ", "zstd:5", "", "", false, false},
      {"emudeck", "EmuDeck",
       "Best format per console, organised in EmuDeck/ES-DE folders.",
       "AUTO", "Normal", "", "emudeck", true, true},
      {"retrodeck", "RetroDECK",
       "Best format per console, organised in RetroDECK folders.",
       "AUTO", "Normal", "", "retrodeck", true, true},
      {"batocera", "Batocera",
       "Best format per console, organised in Batocera folders.",
       "AUTO", "Normal", "", "batocera", true, true},
  };
  return value;
}

std::string plan_explanation(const EmulatorPreset& preset,
                             const PresetPlan& plan) {
  if (!preset.per_console) return preset.description;
  std::ostringstream os;
  os << preset.label << ": " << plan.explanation;
  if (!plan.copy_original) {
    os << " Destination: " << preset.frontend << " console folder.";
  }
  return os.str();
}

}  // namespace

std::vector<EmulatorPreset> list_emulator_presets() { return presets(); }

const EmulatorPreset* find_emulator_preset(const std::string& id) {
  const std::string wanted = lower_ascii(trim(id));
  for (const auto& preset : presets()) {
    if (preset.id == wanted) return &preset;
  }
  return nullptr;
}

PresetPlan plan_emulator_preset(const std::string& id,
                                const std::string& platform,
                                const std::string& input_format,
                                int /*disc_count*/) {
  const std::string wanted = lower_ascii(trim(id));
  if (wanted.empty() || wanted == "auto") {
    PresetPlan plan = auto_plan(platform, input_format);
    plan.explanation = "Automatic: " + plan.explanation;
    return plan;
  }
  const EmulatorPreset* preset = find_emulator_preset(wanted);
  if (!preset) {
    PresetPlan plan;
    plan.preset = wanted;
    plan.explanation = "Unknown preset: " + wanted;
    return plan;
  }
  if (preset->per_console) {
    PresetPlan plan = auto_plan(platform, input_format);
    plan.preset = preset->id;
    plan.frontend = preset->frontend;
    plan.auto_m3u = plan.auto_m3u || preset->auto_m3u;
    plan.explanation = plan_explanation(*preset, plan);
    return plan;
  }
  PresetPlan plan;
  plan.known = true;
  plan.preset = preset->id;
  plan.target_format = preset->target_format;
  plan.compression = preset->compression;
  plan.media = preset->media;
  plan.frontend = preset->frontend;
  plan.auto_m3u = preset->auto_m3u;
  plan.explanation = preset->description;
  return plan;
}

std::string emulator_presets_json() {
  std::ostringstream os;
  os << "[";
  const auto& items = presets();
  for (size_t i = 0; i < items.size(); ++i) {
    const auto& preset = items[i];
    if (i) os << ",";
    os << "{"
       << "\"id\":" << json_string(preset.id) << ","
       << "\"label\":" << json_string(preset.label) << ","
       << "\"description\":" << json_string(preset.description) << ","
       << "\"target_format\":" << json_string(preset.target_format) << ","
       << "\"compression\":" << json_string(preset.compression) << ","
       << "\"media\":" << json_string(preset.media) << ","
       << "\"frontend\":" << json_string(preset.frontend) << ","
       << "\"auto_m3u\":" << json_bool(preset.auto_m3u) << ","
       << "\"per_console\":" << json_bool(preset.per_console) << "}";
  }
  os << "]";
  return os.str();
}

std::string preset_plan_json(const std::string& id, const std::string& platform,
                             const std::string& input_format, int disc_count) {
  const PresetPlan plan =
      plan_emulator_preset(id, platform, input_format, disc_count);
  std::ostringstream os;
  os << "{"
     << "\"known\":" << json_bool(plan.known) << ","
     << "\"preset\":" << json_string(plan.preset) << ","
     << "\"target_format\":" << json_string(plan.target_format) << ","
     << "\"compression\":" << json_string(plan.compression) << ","
     << "\"media\":" << json_string(plan.media) << ","
     << "\"frontend\":" << json_string(plan.frontend) << ","
     << "\"auto_m3u\":" << json_bool(plan.auto_m3u) << ","
     << "\"copy_original\":" << json_bool(plan.copy_original) << ","
     << "\"explanation\":" << json_string(plan.explanation) << "}";
  return os.str();
}

}  // namespace openrom
