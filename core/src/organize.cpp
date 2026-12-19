#include "organize.h"

#include <algorithm>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "common.h"
#include "detector.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

// Supported frontend preset names.
const std::vector<std::string> kFrontends = {
    "batocera",   "retrodeck",  "es-de",     "emudeck",
    "onionos",    "mister",     "romm"};

// Map a detected OpenROM platform to a frontend-specific system folder.
// Returns empty when the frontend doesn't support that platform.
std::string frontend_system_folder_impl(const std::string& frontend,
                                        const std::string& platform) {
  // EmuDeck uses the ES-DE system directory names.
  const std::string front = frontend == "emudeck" ? "es-de" : frontend;
  const std::string p = lower_ascii(platform);

  // Helper to match substrings.
  auto match = [&](const std::initializer_list<std::string>& keys) {
    for (const auto& k : keys) {
      if (p.find(lower_ascii(k)) != std::string::npos) return true;
    }
    return false;
  };

  // Common Nintendo platforms
  const bool is_3ds = match({"nintendo 3ds", "3ds"});
  const bool is_ds = match({"nintendo ds", "nintendo dsi", "nds", "dsi"});
  const bool is_switch = match({"nintendo switch"});
  const bool is_wiiu = match({"wii u"});
  const bool is_wii = match({"wii"});  // excludes wii u handled above
  const bool is_gamecube = match({"gamecube"});
  const bool is_ps1 = match({"ps1", "playstation"}) && !match({"ps2", "psp"});
  const bool is_ps2 = match({"ps2"});
  const bool is_psp = match({"psp"});
  const bool is_ps3 = match({"playstation 3", "ps3"});
  const bool is_dreamcast = match({"dreamcast"});
  const bool is_saturn = match({"saturn"});
  const bool is_sega_cd = match({"sega cd", "mega-cd"});
  const bool is_pce_cd = match({"pc-engine", "turbo"});
  const bool is_neogeo_cd = match({"neo geo"});
  const bool is_xbox = match({"xbox"}) && !match({"xbox 360"});
  const bool is_xbox360 = match({"xbox 360"});

  if (front == "batocera") {
    if (is_3ds) return "nintendo3ds";
    if (is_ds) return "nintendoDS";
    if (is_switch) return "nintendoSwitch";
    if (is_wiiu) return "nintendoWiiU";
    if (is_wii) return "nintendoWii";
    if (is_gamecube) return "nintendoGameCube";
    if (is_ps1) return "sonyPlaystation";
    if (is_ps2) return "sonyPlaystation2";
    if (is_psp) return "sonyPlaystationPortable";
    if (is_ps3) return "sonyPlaystation3";
    if (is_dreamcast) return "segaDreamcast";
    if (is_saturn) return "segaSaturn";
    if (is_sega_cd) return "segaMegaCD";
    if (is_pce_cd) return "necPCEngineCD";
    if (is_neogeo_cd) return "snkNeoGeoCD";
    if (is_xbox) return "microsoftXbox";
    if (is_xbox360) return "microsoftXbox360";
    return {};
  }

  if (front == "retrodeck") {
    if (is_3ds) return "nintendo3ds";
    if (is_ds) return "nintendoDS";
    if (is_switch) return "nintendoSwitch";
    if (is_wiiu) return "nintendoWiiU";
    if (is_wii) return "nintendoWii";
    if (is_gamecube) return "nintendoGameCube";
    if (is_ps1) return "sonyPlaystation";
    if (is_ps2) return "sonyPlaystation2";
    if (is_psp) return "sonyPlaystationPortable";
    if (is_ps3) return "sonyPlaystation3";
    if (is_dreamcast) return "segaDreamcast";
    if (is_saturn) return "segaSaturn";
    if (is_sega_cd) return "segaMegaCD";
    if (is_pce_cd) return "necPCEngineCD";
    if (is_neogeo_cd) return "snkNeoGeoCD";
    if (is_xbox) return "microsoftXbox";
    if (is_xbox360) return "microsoftXbox360";
    return {};
  }

  if (front == "es-de") {
    if (is_3ds) return "nintendo3ds";
    if (is_ds) return "nintendoDS";
    if (is_switch) return "nintendoSwitch";
    if (is_wiiu) return "nintendoWiiU";
    if (is_wii) return "nintendoWii";
    if (is_gamecube) return "nintendoGameCube";
    if (is_ps1) return "psx";
    if (is_ps2) return "ps2";
    if (is_psp) return "psp";
    if (is_ps3) return "ps3";
    if (is_dreamcast) return "dreamcast";
    if (is_saturn) return "saturn";
    if (is_sega_cd) return "segacd";
    if (is_pce_cd) return "pcenginecd";
    if (is_neogeo_cd) return "neogeocd";
    if (is_xbox) return "xbox";
    if (is_xbox360) return "xbox360";
    return {};
  }

  if (front == "onionos") {
    if (is_3ds) return "3DS";
    if (is_ds) return "NDS";
    if (is_switch) return "Switch";
    if (is_wiiu) return "WiiU";
    if (is_wii) return "Wii";
    if (is_gamecube) return "GameCube";
    if (is_ps1) return "PS1";
    if (is_ps2) return "PS2";
    if (is_psp) return "PSP";
    if (is_ps3) return "PS3";
    if (is_dreamcast) return "Dreamcast";
    if (is_saturn) return "Saturn";
    if (is_sega_cd) return "MegaCD";
    if (is_pce_cd) return "PCECD";
    if (is_neogeo_cd) return "NeoGeoCD";
    if (is_xbox) return "Xbox";
    if (is_xbox360) return "Xbox360";
    return {};
  }

  if (front == "mister") {
    if (is_3ds) return {};
    if (is_ds) return {};
    if (is_switch) return {};
    if (is_wiiu) return {};
    if (is_wii) return {};
    if (is_gamecube) return {};
    if (is_ps1) return "psx";
    if (is_ps2) return {};
    if (is_psp) return {};
    if (is_ps3) return {};
    if (is_dreamcast) return "dreamcast";
    if (is_saturn) return "saturn";
    if (is_sega_cd) return "megacd";
    if (is_pce_cd) return "pcecd";
    if (is_neogeo_cd) return "neogeocd";
    if (is_xbox) return {};
    if (is_xbox360) return {};
    return {};
  }

  if (front == "romm") {
    if (is_3ds) return "Nintendo 3DS";
    if (is_ds) return "Nintendo DS";
    if (is_switch) return "Nintendo Switch";
    if (is_wiiu) return "Nintendo Wii U";
    if (is_wii) return "Nintendo Wii";
    if (is_gamecube) return "Nintendo GameCube";
    if (is_ps1) return "Sony PlayStation";
    if (is_ps2) return "Sony PlayStation 2";
    if (is_psp) return "Sony PlayStation Portable";
    if (is_ps3) return "Sony PlayStation 3";
    if (is_dreamcast) return "Sega Dreamcast";
    if (is_saturn) return "Sega Saturn";
    if (is_sega_cd) return "Sega Mega CD";
    if (is_pce_cd) return "NEC PC Engine CD";
    if (is_neogeo_cd) return "SNK Neo Geo CD";
    if (is_xbox) return "Microsoft Xbox";
    if (is_xbox360) return "Microsoft Xbox 360";
    return {};
  }

  return {};
}

}  // namespace

std::string frontend_system_folder(const std::string& frontend,
                                   const std::string& platform) {
  return frontend_system_folder_impl(frontend, platform);
}

std::vector<std::string> list_frontend_presets() { return kFrontends; }

OrganizeResult organize_folder(const std::string& frontend,
                               const std::string& source_folder,
                               const std::string& output_root,
                               bool dry_run) {
  OrganizeResult result;
  result.frontend = frontend;
  result.source_folder = source_folder;
  result.output_root = output_root;
  result.dry_run = dry_run;

  if (!fs::is_directory(from_utf8(source_folder))) {
    result.error = "Source folder not found: " + source_folder;
    return result;
  }

  std::error_code ec;
  for (const auto& entry :
       fs::recursive_directory_iterator(from_utf8(source_folder), ec)) {
    if (ec) break;
    if (!entry.is_regular_file()) continue;
    const std::string path = to_utf8(entry.path());

    FileInfo info;
    std::string detect_error;
    if (!detect_file(path, info, detect_error)) {
      ++result.skipped;
      continue;
    }
    if (info.format == "UNKNOWN") {
      ++result.skipped;
      continue;
    }

    const std::string system =
        frontend_system_folder_impl(frontend, info.platform);
    if (system.empty()) {
      ++result.skipped;
      continue;
    }

    OrganizedRom item;
    item.source_path = path;
    item.detected_platform = info.platform;
    item.frontend_system = system;

    fs::path dest = from_utf8(output_root) / from_utf8(system) /
                    from_utf8(basename(from_utf8(path)));
    item.destination_path = to_utf8(dest);

    result.planned.push_back(std::move(item));

    if (!dry_run) {
      std::error_code mk_ec;
      fs::create_directories(dest.parent_path(), mk_ec);
      if (mk_ec) {
        result.error = "Failed to create " + dest.parent_path().string();
        return result;
      }
      std::error_code cp_ec;
      fs::copy_file(from_utf8(path), dest,
                    fs::copy_options::overwrite_existing, cp_ec);
      if (cp_ec) {
        result.error = "Failed to copy " + path + ": " + cp_ec.message();
        return result;
      }
      ++result.organized;
    } else {
      ++result.organized;
    }
  }

  return result;
}

}  // namespace openrom
