#include "catch.hpp"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "openrom.h"
#include "test_util.h"

namespace {

void set_env(const char* key, const std::string& value) {
#ifdef _WIN32
  _putenv_s(key, value.c_str());
#else
  setenv(key, value.c_str(), 1);
#endif
}

void unset_env(const char* key) {
#ifdef _WIN32
  _putenv_s(key, "");
#else
  unsetenv(key);
#endif
}

void write_text(const testutil::fs::path& path, const std::string& text) {
  testutil::fs::create_directories(path.parent_path());
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  out << text;
}

std::string make_mock_tool(const testutil::fs::path& dir,
                           const std::string& name) {
  const auto script = dir / name;
  write_text(script, "#!/bin/sh\nexit 0\n");
  std::error_code ec;
  testutil::fs::permissions(script,
                            testutil::fs::perms::owner_exec |
                                testutil::fs::perms::group_exec |
                                testutil::fs::perms::others_exec,
                            testutil::fs::perm_options::add, ec);
  return script.string();
}

struct LogCapture {
  std::vector<std::string> lines;
};

void capture_log(const char* line, void* user_data) {
  if (line && user_data) {
    static_cast<LogCapture*>(user_data)->lines.push_back(line);
  }
}

std::vector<uint8_t> make_ips_patch() {
  std::vector<uint8_t> patch = {'P', 'A', 'T', 'C', 'H'};
  patch.push_back(0);
  patch.push_back(0);
  patch.push_back(10);
  patch.push_back(0);
  patch.push_back(10);
  for (int i = 0; i < 10; ++i) patch.push_back(static_cast<uint8_t>(0xA0 + i));
  patch.push_back('E');
  patch.push_back('O');
  patch.push_back('F');
  return patch;
}

}  // namespace

TEST_CASE("C ABI patch applies an IPS file") {
  testutil::TempDir tmp("c_api_patch");
  const auto patch = tmp.path / "patch.ips";
  const auto rom = tmp.path / "rom.bin";
  const auto out = tmp.path / "out.bin";
  std::vector<uint8_t> rom_data(100, 0);
  testutil::write_bytes(patch, make_ips_patch());
  testutil::write_bytes(rom, rom_data);

  OpenRomPatchResult result{};
  REQUIRE(openrom_patch(patch.string().c_str(), rom.string().c_str(),
                        out.string().c_str(), 0, &result));
  CHECK(result.success == 1);
  CHECK(std::string(result.format) == "IPS");
  std::vector<uint8_t> expected = rom_data;
  for (int i = 0; i < 10; ++i) expected[10 + i] = static_cast<uint8_t>(0xA0 + i);
  CHECK(testutil::read_bytes(out) == expected);

  char* format = openrom_patch_format(patch.string().c_str());
  CHECK(std::string(format) == "IPS");
  openrom_free_string(format);
  CHECK(openrom_is_supported_patch(patch.string().c_str()) == 1);
}

TEST_CASE("C ABI ZIP compress and extract") {
  testutil::TempDir tmp("c_api_zip");
  const auto input = tmp.path / "game.iso";
  const auto extract_dir = tmp.path / "extract";
  const std::vector<uint8_t> data = {1, 2, 3, 4, 5};
  testutil::write_bytes(input, data);

  OpenRomCompressionResult compressed{};
  REQUIRE(openrom_compress(input.string().c_str(), tmp.path.string().c_str(),
                           "zip", "normal", 0, &compressed, nullptr, nullptr));
  CHECK(compressed.success == 1);
  const auto archive = tmp.path / "game.zip";
  REQUIRE(testutil::fs::exists(archive));

  OpenRomCompressionResult extracted{};
  REQUIRE(openrom_extract_archive(archive.string().c_str(),
                                  extract_dir.string().c_str(), 0,
                                  &extracted, nullptr, nullptr));
  CHECK(extracted.success == 1);
  CHECK(testutil::read_bytes(extract_dir / "game.iso") == data);
}

#ifndef _WIN32
TEST_CASE("C ABI conversion uses the resolved tool") {
  testutil::TempDir tmp("c_api_convert");
  const auto iso = tmp.path / "game.iso";
  testutil::write_bytes(iso, std::vector<uint8_t>(2048, 0));
  const std::string mock = make_mock_tool(tmp.path, "mock_maxcso");
  set_env("OPENROM_MAXCSO", mock);

  OpenRomConversionOptions options{};
  options.target_format = "CSO";
  options.compression = "Normal";
  OpenRomConversionResult result{};
  REQUIRE(openrom_convert(iso.string().c_str(), tmp.path.string().c_str(),
                          &options, &result, nullptr, nullptr));
  CHECK(result.success == 1);
  CHECK(result.original_size == 2048);
  unset_env("OPENROM_MAXCSO");
}

TEST_CASE("C ABI conversion streams live logs through the callback") {
  testutil::TempDir tmp("c_api_convert_log");
  const auto iso = tmp.path / "game.iso";
  testutil::write_bytes(iso, std::vector<uint8_t>(2048, 0));
  const std::string mock = make_mock_tool(tmp.path, "mock_maxcso_log");
  set_env("OPENROM_MAXCSO", mock);

  OpenRomConversionOptions options{};
  options.target_format = "CSO";
  options.compression = "Normal";
  OpenRomConversionResult result{};
  LogCapture capture;
  REQUIRE(openrom_convert_with_log(iso.string().c_str(), tmp.path.string().c_str(),
                                   &options, &result, nullptr, capture_log,
                                   &capture));
  CHECK(result.success == 1);
  std::string text;
  for (const auto& line : capture.lines) text += line + "\n";
  CHECK(text.find("[ROUTE] ISO -> CSO") != std::string::npos);
  CHECK(text.find("[CMD]") != std::string::npos);
  unset_env("OPENROM_MAXCSO");
}
#endif  // _WIN32
