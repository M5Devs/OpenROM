#include "common.h"
#include "catch.hpp"

#include <string>
#include <vector>

#include "hash.h"
#include "nlohmann/json.hpp"
#include "openrom.h"
#include "plugin.h"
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

namespace {
struct ActionCallbacks {
  std::vector<double> progress;
  std::string logs;
};
void record_progress(double percent, void* user_data) {
  static_cast<ActionCallbacks*>(user_data)->progress.push_back(percent);
}
void record_log(const char* line, void* user_data) {
  static_cast<ActionCallbacks*>(user_data)->logs.append(line);
  static_cast<ActionCallbacks*>(user_data)->logs.append("\n");
}
}  // namespace

TEST_CASE("Phase 3 C ABI inspects and runs a v3 plugin action",
          "[c_api_phase3][v3]") {
#ifndef _WIN32
  testutil::TempDir dir("openrom_capi_plugin_v3");
  const std::string plugin_id = "v3-action";
  const std::string plugin_dir = openrom::to_utf8(dir.path / plugin_id);
  testutil::fs::create_directories(plugin_dir);
  const std::string platform = openrom::current_platform_key();
  const std::string script = "#!/bin/sh\nprintf '%s\\n' \"$1\"\n";
  const auto binary = openrom::from_utf8(plugin_dir) / "bin" / "tool";
  testutil::fs::create_directories(binary.parent_path());
  testutil::write_text(binary, script);
  testutil::fs::permissions(binary, testutil::fs::perms::owner_all |
                                        testutil::fs::perms::group_read |
                                        testutil::fs::perms::group_exec |
                                        testutil::fs::perms::others_read |
                                        testutil::fs::perms::others_exec);
  openrom::Sha256 sha;
  sha.update(reinterpret_cast<const uint8_t*>(script.data()), script.size());
  const auto digest = sha.final();
  static const char* digits = "0123456789abcdef";
  std::string hash;
  for (uint8_t byte : digest) {
    hash.push_back(digits[byte >> 4]);
    hash.push_back(digits[byte & 0x0F]);
  }
  nlohmann::json manifest = {
      {"schemaVersion", 3},
      {"id", plugin_id},
      {"name", "V3 Action"},
      {"version", "0.1.0"},
      {"publisher", {{"id", "publisher"}, {"name", "Publisher"}}},
      {"actions",
       nlohmann::json::array(
           {{{"id", "run"},
             {"execution",
              {{"kind", "process"},
               {"environments",
                {{platform, {{"executable", "bin/tool"}, {"sha256", hash}}}}},
               {"args",
                nlohmann::json::array({{{"kind", "executable"}},
                                       {{"kind", "field"}, {"field", "input"}}})}}}}})},
      {"ui",
       {{"tabs",
         nlohmann::json::array(
             {{{"id", "main"},
               {"label", "Main"},
               {"sections",
                nlohmann::json::array(
                    {{{"elements",
                       nlohmann::json::array(
                           {{{"type", "filePicker"}, {"id", "input"}, {"label", "Input"}},
                            {{"type", "button"}, {"id", "run_button"}, {"label", "Run"}, {"action", "run"}}})}}})}}})}}}};
  testutil::write_text(
      openrom::from_utf8(plugin_dir) / (plugin_id + ".plugin.json"),
      manifest.dump());

  const std::string inspect = call(openrom_plugin_inspect_json(
      openrom::to_utf8(dir.path).c_str(), plugin_id.c_str()));
  REQUIRE(inspect.find("\"success\":true") != std::string::npos);
  REQUIRE(inspect.find("\"actions\"") != std::string::npos);
  REQUIRE(inspect.find("\"ui\"") != std::string::npos);
  REQUIRE(inspect.find("\"run\"") != std::string::npos);

  const std::string listed = call(openrom_plugin_list_json(
      openrom::to_utf8(dir.path).c_str(), "99.0.0"));
  REQUIRE(listed.find("\"count\":1") != std::string::npos);
  REQUIRE(listed.find(plugin_id) != std::string::npos);

  OpenRomPluginActionResult result{};
  ActionCallbacks callbacks;
  const int ok = openrom_run_plugin_action(
      openrom::to_utf8(dir.path).c_str(), plugin_id.c_str(), "run",
      R"({"input":"/tmp/rom.iso"})", openrom::to_utf8(dir.path).c_str(),
      &result, record_progress, record_log, &callbacks);
  INFO(std::string(result.error));
  REQUIRE(ok == 1);
  REQUIRE(result.success == 1);
  REQUIRE(result.exit_code == 0);
  REQUIRE(std::string(result.error).empty());
  REQUIRE(callbacks.logs.find("/tmp/rom.iso") != std::string::npos);
  REQUIRE_FALSE(callbacks.progress.empty());
  REQUIRE(callbacks.progress.back() == 100.0);
#endif
}

TEST_CASE("Phase 3 C ABI runs a v3 top-level execution as default",
          "[c_api_phase3][v3]") {
#ifndef _WIN32
  testutil::TempDir dir("openrom_capi_plugin_v3_default");
  const std::string plugin_id = "v3-default";
  const std::string plugin_dir = openrom::to_utf8(dir.path / plugin_id);
  testutil::fs::create_directories(plugin_dir);
  const std::string platform = openrom::current_platform_key();
  const std::string script = "#!/bin/sh\nprintf '%s\\n' default-ok\n";
  const auto binary = openrom::from_utf8(plugin_dir) / "bin" / "tool";
  testutil::fs::create_directories(binary.parent_path());
  testutil::write_text(binary, script);
  testutil::fs::permissions(binary, testutil::fs::perms::owner_all |
                                        testutil::fs::perms::group_read |
                                        testutil::fs::perms::group_exec |
                                        testutil::fs::perms::others_read |
                                        testutil::fs::perms::others_exec);
  openrom::Sha256 sha;
  sha.update(reinterpret_cast<const uint8_t*>(script.data()), script.size());
  const auto digest = sha.final();
  static const char* digits = "0123456789abcdef";
  std::string hash;
  for (uint8_t byte : digest) {
    hash.push_back(digits[byte >> 4]);
    hash.push_back(digits[byte & 0x0F]);
  }
  nlohmann::json manifest = {
      {"schemaVersion", 3},
      {"id", plugin_id},
      {"name", "V3 Default"},
      {"version", "0.1.0"},
      {"publisher", {{"id", "publisher"}, {"name", "Publisher"}}},
      {"execution",
       {{"kind", "process"},
        {"environments", {{platform, {{"executable", "bin/tool"}, {"sha256", hash}}}}},
        {"args", nlohmann::json::array({{{"kind", "executable"}}})}}}};
  testutil::write_text(
      openrom::from_utf8(plugin_dir) / (plugin_id + ".plugin.json"),
      manifest.dump());

  OpenRomPluginActionResult result{};
  ActionCallbacks callbacks;
  const int ok = openrom_run_plugin_action(
      openrom::to_utf8(dir.path).c_str(), plugin_id.c_str(), "default", "{}",
      openrom::to_utf8(dir.path).c_str(), &result, record_progress, record_log,
      &callbacks);
  INFO(std::string(result.error));
  REQUIRE(ok == 1);
  REQUIRE(result.success == 1);
  REQUIRE(callbacks.logs.find("default-ok") != std::string::npos);
#endif
}
