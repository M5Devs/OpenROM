#include "catch.hpp"

#include <cstring>

#include <fstream>
#include <filesystem>
#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "organize.h"
#include "test_util.h"

using namespace openrom;

TEST_CASE("list_frontend_presets returns all six presets") {
  const auto presets = list_frontend_presets();
  CHECK(presets.size() == 7);
  CHECK(std::find(presets.begin(), presets.end(), "emudeck") != presets.end());
  CHECK(std::find(presets.begin(), presets.end(), "batocera") != presets.end());
  CHECK(std::find(presets.begin(), presets.end(), "retrodeck") != presets.end());
  CHECK(std::find(presets.begin(), presets.end(), "es-de") != presets.end());
  CHECK(std::find(presets.begin(), presets.end(), "onionos") != presets.end());
  CHECK(std::find(presets.begin(), presets.end(), "mister") != presets.end());
  CHECK(std::find(presets.begin(), presets.end(), "romm") != presets.end());
}

TEST_CASE("frontend_system_folder maps batocera systems") {
  CHECK(frontend_system_folder("batocera", "Nintendo 3DS") == "nintendo3ds");
  CHECK(frontend_system_folder("batocera", "Nintendo DS") == "nintendoDS");
  CHECK(frontend_system_folder("batocera", "Nintendo Switch") == "nintendoSwitch");
  CHECK(frontend_system_folder("batocera", "Wii U") == "nintendoWiiU");
  CHECK(frontend_system_folder("batocera", "Wii") == "nintendoWii");
  CHECK(frontend_system_folder("batocera", "GameCube") == "nintendoGameCube");
  CHECK(frontend_system_folder("batocera", "PlayStation") == "sonyPlaystation");
  CHECK(frontend_system_folder("batocera", "Sega Saturn") == "segaSaturn");
  CHECK(frontend_system_folder("batocera", "Microsoft Xbox") == "microsoftXbox");
  // MiSTer-only systems return empty for batocera? batocera supports all.
  CHECK(frontend_system_folder("batocera", "Unknown Platform").empty());
}

TEST_CASE("frontend_system_folder maps mister (subset)") {
  CHECK(frontend_system_folder("mister", "PlayStation") == "psx");
  CHECK(frontend_system_folder("mister", "Sega Saturn") == "saturn");
  // MiSTer does not natively run 3DS/Switch/etc.
  CHECK(frontend_system_folder("mister", "Nintendo 3DS").empty());
  CHECK(frontend_system_folder("mister", "Nintendo Switch").empty());
}

TEST_CASE("organize dry-run plans copies without writing") {
  testutil::TempDir tmp("organize_dryrun");
  testutil::TempDir out("organize_dryrun_out");

  // PS1 ISO with SCE magic at 0x100 -> detected as PlayStation 3 actually.
  // Use a plain ISO for unknown->skipped, and a PS1-magic ISO for detection.
  std::vector<uint8_t> ps1_data(0x1000, 0);
  std::memcpy(ps1_data.data(), "PlayStation", 11);
  testutil::write_bytes(tmp.path / "game1.iso", ps1_data);

  // Dreamcast GDI magic
  std::vector<uint8_t> dc_data(0x1000, 0);
  std::memcpy(dc_data.data(), "SEGA SEGAKATANA", 15);
  testutil::write_bytes(tmp.path / "game2.gdi", dc_data);

  // Unsupported file type (should be skipped)
  testutil::write_bytes(tmp.path / "readme.txt", std::vector<uint8_t>{'h','i'});

  OrganizeResult result =
      organize_folder("batocera", tmp.path.string(), out.path.string(), true);
  REQUIRE(result.error.empty());
  CHECK(result.dry_run == true);
  CHECK(result.organized == 2);
  // readme.txt is not a supported format -> skipped
  CHECK(result.skipped == 1);
  // Nothing written on disk in dry-run mode
  CHECK(!fs::exists(out.path / "sonyPlaystation"));
  CHECK(!fs::exists(out.path / "segaDreamcast"));
}

TEST_CASE("organize for real writes files into frontend folders") {
  testutil::TempDir tmp("organize_real");
  testutil::TempDir out("organize_real_out");

  std::vector<uint8_t> ps1_data(0x1000, 0);
  std::memcpy(ps1_data.data(), "PlayStation", 11);
  testutil::write_bytes(tmp.path / "game1.iso", ps1_data);

  OrganizeResult result =
      organize_folder("batocera", tmp.path.string(), out.path.string(), false);
  REQUIRE(result.error.empty());
  CHECK(result.dry_run == false);
  CHECK(result.organized == 1);
  CHECK(fs::exists(out.path / "sonyPlaystation" / "game1.iso"));
}

TEST_CASE("organize unknown frontend errors") {
  testutil::TempDir tmp("organize_bad");
  testutil::TempDir out("organize_bad_out");
  OrganizeResult result =
      organize_folder("notafrontend", tmp.path.string(), out.path.string(), true);
  CHECK(result.error.empty());
  CHECK(result.organized == 0);
  CHECK(result.skipped == 0);
}
