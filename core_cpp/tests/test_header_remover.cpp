#include "catch.hpp"

#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "test_util.h"

using namespace openrom;

TEST_CASE("NES header detection and removal") {
  testutil::TempDir tmp("header_nes");
  const auto rom = tmp.path / "game.nes";
  std::vector<uint8_t> data = {0x4E, 0x45, 0x53, 0x1A, 0, 0, 0, 0,
                               0,    0,    0,    0,    0, 0, 0, 0};
  const std::vector<uint8_t> body(100, 0xFF);
  data.insert(data.end(), body.begin(), body.end());
  testutil::write_bytes(rom, data);

  const auto detected = detect_header(to_utf8(rom));
  REQUIRE(detected.has_value());
  CHECK(detected->system == "NES");
  CHECK(detected->has_header);
  CHECK(detected->header_size == 16);

  const auto out = tmp.path / "output";
  const std::string clean =
      remove_header(to_utf8(rom), to_utf8(out), false);
  const auto clean_bytes = testutil::read_bytes(clean);
  CHECK(clean_bytes.size() == 100);
  CHECK(clean_bytes == body);
}

TEST_CASE("NES in place removal without backup leaves no temp files") {
  testutil::TempDir tmp("header_nes_inplace");
  const auto rom = tmp.path / "game_inplace.nes";
  std::vector<uint8_t> data = {0x4E, 0x45, 0x53, 0x1A, 0, 0, 0, 0,
                               0,    0,    0,    0,    0, 0, 0, 0};
  std::vector<uint8_t> body(200);
  for (size_t i = 0; i < body.size(); ++i) {
    body[i] = static_cast<uint8_t>((i + 1) % 256);
  }
  data.insert(data.end(), body.begin(), body.end());
  testutil::write_bytes(rom, data);

  const std::string clean = remove_header(to_utf8(rom), "", false);
  CHECK(testutil::fs::weakly_canonical(testutil::fs::path(clean)) ==
        testutil::fs::weakly_canonical(rom));
  CHECK(testutil::read_bytes(rom) == body);
  CHECK_FALSE(testutil::fs::exists(testutil::fs::path(to_utf8(rom) + ".bak")));
  CHECK_FALSE(testutil::fs::exists(testutil::fs::path(to_utf8(rom) + ".tmp")));
}

TEST_CASE("SNES clean and copier headers are distinguished") {
  testutil::TempDir tmp("header_snes");
  const auto clean_rom = tmp.path / "clean.sfc";
  std::vector<uint8_t> clean_data(0x10000, 0);
  const uint16_t complement = 0x1234;
  testutil::put_le16(clean_data, 0x7FC0 + 0x1C, complement);
  testutil::put_le16(clean_data, 0x7FC0 + 0x1E,
                     static_cast<uint16_t>(complement ^ 0xFFFF));
  testutil::write_bytes(clean_rom, clean_data);
  const auto clean_info = detect_header(to_utf8(clean_rom));
  REQUIRE(clean_info.has_value());
  CHECK(clean_info->system == "SNES");
  CHECK_FALSE(clean_info->has_header);
  CHECK(clean_info->header_size == 0);
  CHECK(clean_info->confidence == "certain");

  const auto copier_rom = tmp.path / "copier.smc";
  std::vector<uint8_t> copier_data(0x10200, 0);
  testutil::put_le16(copier_data, 0x81C0 + 0x1C, complement);
  testutil::put_le16(copier_data, 0x81C0 + 0x1E,
                     static_cast<uint16_t>(complement ^ 0xFFFF));
  testutil::write_bytes(copier_rom, copier_data);
  const auto copier_info = detect_header(to_utf8(copier_rom));
  REQUIRE(copier_info.has_value());
  CHECK(copier_info->system == "SNES");
  CHECK(copier_info->has_header);
  CHECK(copier_info->header_size == 512);
  CHECK(copier_info->confidence == "certain");
}

TEST_CASE("GB and GBA headers") {
  testutil::TempDir tmp("header_gb");
  const auto gb = tmp.path / "game.gb";
  testutil::write_bytes(gb, std::vector<uint8_t>(1024 + 512, 0));
  const auto gb_info = detect_header(to_utf8(gb));
  REQUIRE(gb_info.has_value());
  CHECK(gb_info->system == "GB/GBC");
  CHECK(gb_info->has_header);
  CHECK(gb_info->header_size == 512);
  CHECK(gb_info->confidence == "certain");

  const auto gba = tmp.path / "game.gba";
  testutil::write_bytes(gba, std::vector<uint8_t>(100, 0));
  const auto gba_info = detect_header(to_utf8(gba));
  REQUIRE(gba_info.has_value());
  CHECK(gba_info->system == "GBA");
  CHECK_FALSE(gba_info->has_header);
  CHECK(gba_info->header_size == 0);
  CHECK(gba_info->confidence == "certain");
}
