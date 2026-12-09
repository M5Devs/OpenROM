#include "catch.hpp"

#include <cstring>
#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "test_util.h"

using namespace openrom;

namespace {

const uint8_t kSync[12] = {0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                           0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00};

std::vector<uint8_t> sector_with_mode(uint8_t mode, size_t sync_offset = 0) {
  std::vector<uint8_t> data(2352, 0);
  std::memcpy(data.data() + sync_offset, kSync, sizeof(kSync));
  if (sync_offset == 0) data[15] = mode;
  return data;
}

}  // namespace

TEST_CASE("detectBinMode reads the raw sector sync pattern") {
  testutil::TempDir tmp("cue_mode");
  const auto mode1 = tmp.path / "mode1.bin";
  testutil::write_bytes(mode1, sector_with_mode(1));
  CHECK(detect_bin_mode(to_utf8(mode1)) == "MODE1/2352");

  const auto mode2 = tmp.path / "mode2.bin";
  testutil::write_bytes(mode2, sector_with_mode(2));
  CHECK(detect_bin_mode(to_utf8(mode2)) == "MODE2/2352");

  const auto mode2_offset = tmp.path / "mode2_offset.bin";
  testutil::write_bytes(mode2_offset, sector_with_mode(0, 16));
  CHECK(detect_bin_mode(to_utf8(mode2_offset)) == "MODE2/2352");
}

TEST_CASE("detectBinMode falls back to size divisibility") {
  testutil::TempDir tmp("cue_mode_size");
  const auto mode1_2048 = tmp.path / "mode1_2048.bin";
  testutil::write_bytes(mode1_2048, std::vector<uint8_t>(2048, 0));
  CHECK(detect_bin_mode(to_utf8(mode1_2048)) == "MODE1/2048");

  const auto mode2_2352 = tmp.path / "mode2_2352.bin";
  testutil::write_bytes(mode2_2352, std::vector<uint8_t>(2352, 0));
  CHECK(detect_bin_mode(to_utf8(mode2_2352)) == "MODE2/2352");

  const auto fallback = tmp.path / "fallback.bin";
  testutil::write_bytes(fallback, std::vector<uint8_t>(1000, 0));
  CHECK(detect_bin_mode(to_utf8(fallback)) == "MODE2/2352");
}

TEST_CASE("generateCue writes a single-track BINARY cue sheet") {
  testutil::TempDir tmp("cue_generate");
  const auto bin = tmp.path / "game.bin";
  testutil::write_bytes(bin, sector_with_mode(1));
  const auto out = tmp.path / "out";
  testutil::fs::create_directories(out);

  const std::string cue_path = generate_cue(to_utf8(bin), to_utf8(out));
  const std::string cue = testutil::read_text(cue_path);
  CHECK(cue.find("FILE \"game.bin\" BINARY") != std::string::npos);
  CHECK(cue.find("  TRACK 01 MODE1/2352") != std::string::npos);
  CHECK(cue.find("    INDEX 01 00:00:00") != std::string::npos);
}

TEST_CASE("generateCue rejects a missing BIN") {
  testutil::TempDir tmp("cue_generate_missing");
  try {
    generate_cue(to_utf8(tmp.path / "nope.bin"), "");
    FAIL("expected a runtime_error");
  } catch (const std::runtime_error& error) {
    CHECK(std::string(error.what()).find("BIN file not found") !=
          std::string::npos);
  }
}
