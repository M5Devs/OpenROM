#include "catch.hpp"

#include <cstring>
#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "test_util.h"

using namespace openrom;

namespace {

std::vector<uint8_t> make_ipbin() {
  std::vector<uint8_t> data(2048, 0x20);
  std::memcpy(data.data(), "SEGA SEGAKATANA", 15);
  std::memcpy(data.data() + 0x10, "SEGA ENTERPRISES", 16);
  std::memcpy(data.data() + 0x20, "T-12345", 7);
  std::memcpy(data.data() + 0x50, "JUE", 3);
  return data;
}

}  // namespace

TEST_CASE("parseGdi reads track metadata and sizes") {
  testutil::TempDir tmp("gdi_parse");
  testutil::write_bytes(tmp.path / "track01.bin", std::vector<uint8_t>(2352, 0));
  std::vector<uint8_t> track2(2352, 0);
  const auto ip = make_ipbin();
  std::memcpy(track2.data() + 16, ip.data(), ip.size());
  testutil::write_bytes(tmp.path / "track02.bin", track2);
  testutil::write_bytes(tmp.path / "track03.bin", std::vector<uint8_t>(2352, 0));
  testutil::write_text(tmp.path / "game.gdi",
                       "3\n"
                       "1 0 4 2352 track01.bin 0\n"
                       "2 45000 4 2352 track02.bin 0\n"
                       "3 100000 0 2352 track03.bin 0\n");

  const auto tracks = parse_gdi(to_utf8(tmp.path / "game.gdi"));
  REQUIRE(tracks.size() == 3);
  CHECK(tracks[0].number == 1);
  CHECK(tracks[0].lba == 0);
  CHECK(tracks[0].track_type == 4);
  CHECK(tracks[0].sector_size == 2352);
  CHECK(testutil::fs::path(tracks[0].filename).filename() == "track01.bin");
  CHECK(tracks[0].filesize == 2352);
  CHECK(tracks[1].lba == 45000);
  CHECK(tracks[2].track_type == 0);
}

TEST_CASE("extractIpbinFromGdi prefers the high density data track") {
  testutil::TempDir tmp("gdi_extract");
  testutil::write_bytes(tmp.path / "track01.bin", std::vector<uint8_t>(2352, 0));
  std::vector<uint8_t> track2(2352, 0);
  const auto ip = make_ipbin();
  std::memcpy(track2.data() + 16, ip.data(), ip.size());
  testutil::write_bytes(tmp.path / "track02.bin", track2);
  testutil::write_text(tmp.path / "game.gdi",
                       "2\n"
                       "1 0 4 2352 track01.bin 0\n"
                       "2 45000 4 2352 track02.bin 0\n");

  const auto extracted = extract_ipbin_from_gdi(to_utf8(tmp.path / "game.gdi"));
  REQUIRE(extracted.size() == 2048);
  CHECK(extracted == ip);
}

TEST_CASE("gdiJson reports Data and Audio track types") {
  testutil::TempDir tmp("gdi_json");
  testutil::write_bytes(tmp.path / "track01.bin", std::vector<uint8_t>(2352, 0));
  testutil::write_bytes(tmp.path / "track02.bin", std::vector<uint8_t>(2352, 0));
  testutil::write_text(tmp.path / "game.gdi",
                       "2\n"
                       "1 0 4 2352 track01.bin 0\n"
                       "2 100000 0 2352 track02.bin 0\n");
  const std::string json = gdi_json(to_utf8(tmp.path / "game.gdi"));
  CHECK(json.find("\"type\":\"Data\"") != std::string::npos);
  CHECK(json.find("\"type\":\"Audio\"") != std::string::npos);
  CHECK(json.find("\"filename\":\"track01.bin\"") != std::string::npos);
}

TEST_CASE("extractIpbinFromGdi rejects a GDI without data tracks") {
  testutil::TempDir tmp("gdi_no_data");
  testutil::write_bytes(tmp.path / "track01.bin", std::vector<uint8_t>(2352, 0));
  testutil::write_text(tmp.path / "game.gdi",
                       "1\n"
                       "1 0 0 2352 track01.bin 0\n");
  try {
    extract_ipbin_from_gdi(to_utf8(tmp.path / "game.gdi"));
    FAIL("expected a runtime_error");
  } catch (const std::runtime_error& error) {
    CHECK(std::string(error.what()).find("No data tracks") !=
          std::string::npos);
  }
}
