#include "common.h"
#include "catch.hpp"

#include <cstdio>
#include <string>
#include <vector>

#include "hash.h"
#include "renamer.h"
#include "test_util.h"

namespace {

using testutil::TempDir;
using testutil::write_text;

std::string crc_hex(const std::vector<uint8_t>& data) {
  openrom::Crc32 crc;
  crc.update(data.data(), data.size());
  char buffer[9]{};
  std::snprintf(buffer, sizeof(buffer), "%08x", crc.final());
  return buffer;
}

std::string make_dat(const std::vector<uint8_t>& data,
                     const std::string& rom_name) {
  std::string xml = "<?xml version=\"1.0\"?>\n<datafile>\n";
  xml += "  <header>\n    <name>Nintendo - NES</name>\n";
  xml += "    <description>NES DAT</description>\n";
  xml += "    <url>https://no-intro.org/nes.dat</url>\n  </header>\n";
  xml += "  <game name=\"Super Mario Bros. (World)\">\n";
  xml += "    <description>Super Mario Bros. (World)</description>\n";
  xml += "    <rom name=\"" + rom_name + "\" size=\"" +
         std::to_string(data.size()) + "\" crc=\"" + crc_hex(data) +
         "\" md5=\"00\" sha1=\"00\"/>\n";
  xml += "  </game>\n</datafile>\n";
  return xml;
}

}  // namespace

TEST_CASE("safe_rom_filename sanitizes path-unsafe names", "[renamer]") {
  using openrom::safe_rom_filename;
  REQUIRE(safe_rom_filename("a/b:c*?\"<>|.bin", "fallback.bin") ==
          "a_b_c______.bin");
  REQUIRE(safe_rom_filename("CON.bin", "fallback.bin") == "_CON.bin");
  REQUIRE(safe_rom_filename("aux", "fallback.bin") == "_aux");
  REQUIRE(safe_rom_filename("COM1.rom", "fallback.bin") == "_COM1.rom");
  REQUIRE(safe_rom_filename("..", "fallback.bin") == "fallback.bin");
  REQUIRE(safe_rom_filename("  x.bin.  ", "fallback.bin") == "x.bin");
  REQUIRE(safe_rom_filename("", "fallback.bin") == "fallback.bin");
  std::string long_name(300, 'a');
  long_name += ".bin";
  REQUIRE(safe_rom_filename(long_name, "fallback.bin").size() == 200);
  REQUIRE(safe_rom_filename(long_name, "fallback.bin").substr(196) == ".bin");
}

TEST_CASE("read_dat_header identifies No-Intro source", "[renamer]") {
  TempDir dir("openrom_renamer_header");
  const auto dat = dir.path / "nes.dat";
  write_text(dat, make_dat({1, 2, 3}, "rom.nes"));
  openrom::DatHeaderInfo header;
  std::string error;
  REQUIRE(openrom::read_dat_header(openrom::to_utf8(dat), header, error));
  REQUIRE(header.name == "Nintendo - NES");
  REQUIRE(header.source == "No-Intro");
  REQUIRE(header.game_count == 1);
}

TEST_CASE("read_dat_header handles tags across read chunks", "[renamer]") {
  TempDir dir("openrom_renamer_header_chunks");
  const auto dat = dir.path / "chunked.dat";
  std::string xml =
      "<?xml version=\"1.0\"?>\n<datafile>\n<header>\n"
      "<name>Chunked DAT</name>\n"
      "<description>";
  xml.append(66000, ' ');
  xml += "</description>\n</header>\n"
         "<game name=\"Chunk Boundary (USA)\">"
         "<rom name=\"chunk.lnx\" size=\"1\" crc=\"00000000\"/>"
         "</game>\n</datafile>\n";
  write_text(dat, xml);

  openrom::DatHeaderInfo header;
  std::string error;
  REQUIRE(openrom::read_dat_header(openrom::to_utf8(dat), header, error));
  REQUIRE(header.name == "Chunked DAT");
  REQUIRE(header.game_count == 1);
}

TEST_CASE("scan_folder matches CRC and suggests canonical filename",
          "[renamer]") {
  TempDir dir("openrom_renamer_scan");
  const std::vector<uint8_t> data = {1, 2, 3, 4, 5};
  const auto dat = dir.path / "nes.dat";
  write_text(dat, make_dat(data, "Super Mario Bros. (World).nes"));
  const auto rom = dir.path / "mystery.nes";
  testutil::write_bytes(rom, data);

  std::vector<openrom::RomScanResult> results;
  std::string error;
  REQUIRE(openrom::scan_folder(openrom::to_utf8(dir.path),
                               {openrom::to_utf8(dat)}, results, error));
  REQUIRE(results.size() == 1);
  REQUIRE(results[0].matched);
  REQUIRE(results[0].canonical_name == "Super Mario Bros. (World)");
  REQUIRE(results[0].suggested_filename() == "Super Mario Bros. (World).nes");
}

TEST_CASE("rename_roms dry-run and actual rename", "[renamer]") {
  TempDir dir("openrom_renamer_apply");
  const std::vector<uint8_t> data = {9, 8, 7};
  const auto dat = dir.path / "nes.dat";
  write_text(dat, make_dat(data, "Canonical.nes"));
  const auto rom = dir.path / "mystery.nes";
  testutil::write_bytes(rom, data);

  std::vector<openrom::RomScanResult> results;
  std::string error;
  REQUIRE(openrom::scan_folder(openrom::to_utf8(dir.path),
                               {openrom::to_utf8(dat)}, results, error));
  auto dry = openrom::rename_roms(results, true);
  REQUIRE(dry.size() == 1);
  REQUIRE(dry[0].success);
  REQUIRE(testutil::fs::exists(rom));

  auto applied = openrom::rename_roms(results, false);
  REQUIRE(applied.size() == 1);
  REQUIRE(applied[0].success);
  REQUIRE(testutil::fs::exists(dir.path / "Canonical.nes"));
  REQUIRE_FALSE(testutil::fs::exists(rom));
}

TEST_CASE("rename_roms never escapes the source folder", "[renamer]") {
  openrom::RomScanResult result;
  result.filepath = "/tmp/rom.bin";
  result.filename = "rom.bin";
  result.matched = true;
  result.rom_name = "../../escaped.bin";
  REQUIRE(result.suggested_filename() == ".._.._escaped.bin");
}

TEST_CASE("1G1R prefers region, revision and final dumps", "[1g1r]") {
  const std::vector<std::string> priority = {"USA", "Europe", "Japan"};
  REQUIRE(openrom::extract_clean_title("Game (USA) (Rev 1).chd") == "Game");
  REQUIRE(openrom::extract_clean_title("Game (Disc 1).chd") == "Game (Disc 1)");
  REQUIRE(openrom::extract_clean_title("Game (Japan).chd") == "Game");
  REQUIRE(openrom::is_companion_file("Game.cue"));
  REQUIRE(openrom::is_companion_file("Game (Track 1).bin"));
  REQUIRE_FALSE(openrom::is_companion_file("Game.chd"));

  TempDir dir("openrom_1g1r");
  for (const auto& name : {"Game (Japan).chd", "Game (USA) (Rev 1).chd",
                           "Game (Europe) [!].chd", "Game (USA) (Beta).chd"}) {
    testutil::write_bytes(dir.path / name, {1});
  }
  openrom::OneGOneRSummary summary;
  std::string error;
  REQUIRE(openrom::filter_1g1r(openrom::to_utf8(dir.path), priority, true,
                               false, summary, error));
  REQUIRE(summary.kept_count == 1);
  REQUIRE(summary.moved_count == 3);
  REQUIRE(summary.total_files == 4);
  const auto& winner = summary.results.front();
  REQUIRE(winner.filename == "Game (USA) (Rev 1).chd");
  REQUIRE(winner.is_winner);
}

TEST_CASE("1G1R moves duplicates when requested", "[1g1r]") {
  TempDir dir("openrom_1g1r_move");
  testutil::write_bytes(dir.path / "Game (Europe).chd", {1});
  testutil::write_bytes(dir.path / "Game (USA).chd", {1});
  const auto losers = dir.path / "Game (Europe).chd";
  openrom::OneGOneRSummary summary;
  std::string error;
  REQUIRE(openrom::filter_1g1r(openrom::to_utf8(dir.path), {"USA", "Europe"},
                               false, true, summary, error));
  REQUIRE(summary.kept_count == 1);
  REQUIRE(summary.moved_count == 1);
  REQUIRE_FALSE(testutil::fs::exists(losers));
  REQUIRE(testutil::fs::exists(dir.path / "_duplicates" / "Game (Europe).chd"));
}
