#include "common.h"
#include "catch.hpp"

#include <string>

#include "openrom.h"
#include "test_util.h"

namespace {
std::string call(char* value) {
  const std::string text = value ? value : "";
  openrom_free_string(value);
  return text;
}
}  // namespace

TEST_CASE("Phase 3 C ABI parses and audits MAME DATs", "[c_api_phase3]") {
  testutil::TempDir dir("openrom_capi_mame");
  const auto dat = dir.path / "mame.xml";
  testutil::write_text(dat, R"(<datafile><header><name>Test DAT</name><description>D</description></header><machine name="game"><description>Game</description><rom name="a.bin" size="2" crc="00000000"/></machine></datafile>)");
  const std::string parsed = call(openrom_mame_dat_json(openrom::to_utf8(dat).c_str()));
  REQUIRE(parsed.find("Test DAT") != std::string::npos);
  const std::string report = call(openrom_mame_audit_json(
      openrom::to_utf8(dat).c_str(), openrom::to_utf8(dir.path).c_str(), 1, 1, 0,
      0));
  REQUIRE(report.find("total_games") != std::string::npos);
  REQUIRE(report.find("\"missing_set\":1") != std::string::npos);
  const std::string header =
      call(openrom_dat_header_json(openrom::to_utf8(dat).c_str()));
  REQUIRE(header.find("Test DAT") != std::string::npos);
}

TEST_CASE("Phase 3 C ABI scans and 1G1R filters", "[c_api_phase3]") {
  testutil::TempDir dir("openrom_capi_scan");
  testutil::write_bytes(dir.path / "Game (USA).chd", {1});
  testutil::write_bytes(dir.path / "Game (Japan).chd", {2});
  const std::string scan =
      call(openrom_rom_scan_json(openrom::to_utf8(dir.path).c_str(), nullptr, 0));
  REQUIRE(scan.find("Game (USA).chd") != std::string::npos);
  const std::string summary = call(openrom_1g1r_json(
      openrom::to_utf8(dir.path).c_str(), "USA,Japan", 1, 0));
  REQUIRE(summary.find("\"kept_count\":1") != std::string::npos);
  REQUIRE(summary.find("Game (USA).chd") != std::string::npos);
}

TEST_CASE("Phase 3 C ABI initialises and validates a plugin", "[c_api_phase3]") {
  testutil::TempDir dir("openrom_capi_plugin");
  const std::string plugin_dir = openrom::to_utf8(dir.path / "plugin");
  const std::string init = call(openrom_plugin_init_json(
      plugin_dir.c_str(), "My Plugin", "my-plugin", "Utility", "3.9.0"));
  REQUIRE(init.find("\"success\":true") != std::string::npos);
  const std::string valid =
      call(openrom_plugin_validate_json(plugin_dir.c_str(), "3.9.0"));
  REQUIRE(valid.find("\"valid\":true") != std::string::npos);
}
