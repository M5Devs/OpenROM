#include "catch.hpp"

#include <string>

#include "presets.h"

using namespace openrom;

TEST_CASE("emulator presets are listed with stable ids") {
  const auto presets = list_emulator_presets();
  CHECK(presets.size() >= 7);
  CHECK(find_emulator_preset("pcsx2") != nullptr);
  CHECK(find_emulator_preset("duckstation") != nullptr);
  CHECK(find_emulator_preset("ppsspp") != nullptr);
  CHECK(find_emulator_preset("dolphin") != nullptr);
  CHECK(find_emulator_preset("emudeck") != nullptr);
  CHECK(find_emulator_preset("missing") == nullptr);
}

TEST_CASE("PCSX2 preset uses CHD DVD mode") {
  const auto plan = plan_emulator_preset("pcsx2", "PS2", "ISO", 1);
  CHECK(plan.known);
  CHECK(plan.target_format == "CHD");
  CHECK(plan.media == "dvd");
  CHECK_FALSE(plan.copy_original);
}

TEST_CASE("DuckStation preset uses CHD CD mode and M3U") {
  const auto plan = plan_emulator_preset("duckstation", "PS1", "CUE", 2);
  CHECK(plan.known);
  CHECK(plan.target_format == "CHD");
  CHECK(plan.media == "cd");
  CHECK(plan.auto_m3u);
}

TEST_CASE("PPSSPP preset pins CSO") {
  const auto plan = plan_emulator_preset("ppsspp", "PSP", "ISO", 1);
  CHECK(plan.target_format == "CSO");
  CHECK(plan.media.empty());
}

TEST_CASE("Dolphin preset pins RVZ zstd:5") {
  const auto plan = plan_emulator_preset("dolphin", "GameCube", "ISO", 1);
  CHECK(plan.target_format == "RVZ");
  CHECK(plan.compression == "zstd:5");
}

TEST_CASE("EmuDeck preset chooses per-console formats") {
  CHECK(plan_emulator_preset("emudeck", "PS2", "ISO", 1).target_format ==
        "CHD");
  CHECK(plan_emulator_preset("emudeck", "PS2", "ISO", 1).media == "dvd");
  CHECK(plan_emulator_preset("emudeck", "PS1", "CUE", 1).media == "cd");
  CHECK(plan_emulator_preset("emudeck", "PSP", "ISO", 1).target_format ==
        "CSO");
  CHECK(plan_emulator_preset("emudeck", "Wii", "ISO", 1).target_format ==
        "RVZ");
  CHECK(plan_emulator_preset("emudeck", "Nintendo DS", "NDS", 1)
            .copy_original);
}

TEST_CASE("unknown preset is rejected") {
  const auto plan = plan_emulator_preset("nope", "PS2", "ISO", 1);
  CHECK_FALSE(plan.known);
}

TEST_CASE("auto plan keeps CD containers together as CHD") {
  const auto cue = plan_emulator_preset("auto", "Unknown", "CUE", 1);
  CHECK(cue.known);
  CHECK(cue.target_format == "CHD");
  CHECK(cue.media == "cd");
  CHECK_FALSE(cue.copy_original);
  const auto gdi = plan_emulator_preset("emudeck", "Unknown", "GDI", 1);
  CHECK(gdi.target_format == "CHD");
  CHECK(gdi.media == "cd");
}
