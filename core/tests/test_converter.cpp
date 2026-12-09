#include "catch.hpp"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "converter.h"
#include "detector.h"
#include "test_util.h"
#include "tools.h"

using namespace openrom;

#ifndef _WIN32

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

std::string make_mock_tool(const testutil::fs::path& dir,
                           const std::string& name) {
  const auto args_file = dir / (name + "_args.txt");
  const auto script = dir / name;
  std::ofstream out(script, std::ios::binary | std::ios::trunc);
  out << "#!/bin/sh\nprintf '%s\\n' \"$@\" > \"" << args_file.string()
      << "\"\nexit 0\n";
  out.close();
  std::error_code ec;
  testutil::fs::permissions(script,
                            testutil::fs::perms::owner_exec |
                                testutil::fs::perms::group_exec |
                                testutil::fs::perms::others_exec,
                            testutil::fs::perm_options::add, ec);
  return script.string();
}

std::vector<std::string> read_lines(const testutil::fs::path& path) {
  std::ifstream in(path);
  std::vector<std::string> lines;
  std::string line;
  while (std::getline(in, line)) lines.push_back(line);
  return lines;
}

bool contains(const std::vector<std::string>& values, const std::string& value) {
  for (const auto& item : values) {
    if (item == value) return true;
  }
  return false;
}

}  // namespace

TEST_CASE("CSO pins --block=2048 for every compression level") {
  testutil::TempDir tmp("converter_cso");
  const auto iso = tmp.path / "psp_game.iso";
  testutil::write_bytes(iso, std::vector<uint8_t>(2048, 0));
  const std::string mock = make_mock_tool(tmp.path, "mock_maxcso");
  set_env("OPENROM_MAXCSO", mock);

  for (const std::string level : {"Normal", "High", "Max"}) {
    ConversionJob job;
    job.filepath = iso.string();
    job.output_dir = tmp.path.string();
    job.target_format = "CSO";
    job.compression = level;
    Converter converter;
    REQUIRE(converter.convert(job));
    const auto args = read_lines(tmp.path / "mock_maxcso_args.txt");
    CHECK(contains(args, "--block=2048"));
    int block_count = 0;
    for (const auto& arg : args) {
      if (arg.rfind("--block=", 0) == 0) ++block_count;
    }
    CHECK(block_count == 1);
    CHECK_FALSE(contains(args, "--format=zso"));
    CHECK(openrom::get_extension(args.back()) == "cso");
  }
  unset_env("OPENROM_MAXCSO");
}

TEST_CASE("ZSO pins block size and requests lz4brute only") {
  testutil::TempDir tmp("converter_zso");
  const auto iso = tmp.path / "psp_game.iso";
  testutil::write_bytes(iso, std::vector<uint8_t>(2048, 0));
  const std::string mock = make_mock_tool(tmp.path, "mock_maxcso_zso");
  set_env("OPENROM_MAXCSO", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "ZSO";
  job.compression = "Max";
  Converter converter;
  REQUIRE(converter.convert(job));
  const auto args = read_lines(tmp.path / "mock_maxcso_zso_args.txt");
  CHECK(contains(args, "--block=2048"));
  CHECK(contains(args, "--format=zso"));
  CHECK(contains(args, "--use-lz4brute"));
  CHECK_FALSE(contains(args, "--use-zopfli"));
  CHECK_FALSE(contains(args, "--use-zlib"));
  CHECK(openrom::get_extension(args.back()) == "zso");
  unset_env("OPENROM_MAXCSO");
}

TEST_CASE("CSO keeps --block=2048 on a multi-gigabyte ISO") {
  testutil::TempDir tmp("converter_cso_large");
  const auto iso = tmp.path / "ps2_game.iso";
  {
    std::ofstream out(iso, std::ios::binary | std::ios::trunc);
    out.seekp(6LL * 1024 * 1024 * 1024 - 1);
    out.put('\0');
  }
  const std::string mock = make_mock_tool(tmp.path, "mock_maxcso_large");
  set_env("OPENROM_MAXCSO", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CSO";
  job.compression = "Normal";
  Converter converter;
  REQUIRE(converter.convert(job));
  const auto args = read_lines(tmp.path / "mock_maxcso_large_args.txt");
  CHECK(contains(args, "--block=2048"));
  unset_env("OPENROM_MAXCSO");
}

TEST_CASE("CHD magic routes CD and DVD platforms correctly") {
  testutil::TempDir tmp("converter_chd");
  const std::string mock = make_mock_tool(tmp.path, "mock_chdman");
  set_env("OPENROM_CHDMAN", mock);

  const auto cd_iso = tmp.path / "ps1_game.iso";
  std::vector<uint8_t> cd_data(2352 * 40, 0);
  std::memcpy(cd_data.data() + 0x1100, "PLAYSTATION", 11);
  testutil::write_bytes(cd_iso, cd_data);

  ConversionJob cd_job;
  cd_job.filepath = cd_iso.string();
  cd_job.output_dir = tmp.path.string();
  cd_job.target_format = "CHD";
  Converter converter;
  REQUIRE(converter.convert(cd_job));
  auto args = read_lines(tmp.path / "mock_chdman_args.txt");
  CHECK(contains(args, "createcd"));
  CHECK(contains(args, "cdlz"));

  const auto dvd_iso = tmp.path / "xbox_game.iso";
  std::vector<uint8_t> dvd_data(0x9000, 0);
  std::memcpy(dvd_data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(dvd_iso, dvd_data);

  ConversionJob dvd_job;
  dvd_job.filepath = dvd_iso.string();
  dvd_job.output_dir = tmp.path.string();
  dvd_job.target_format = "CHD";
  REQUIRE(converter.convert(dvd_job));
  args = read_lines(tmp.path / "mock_chdman_args.txt");
  CHECK(contains(args, "createdvd"));
  CHECK(contains(args, "zlib"));
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("SIMD selects chdman-simd on x86_64 with fallback") {
  testutil::TempDir tmp("converter_simd");
  const auto iso = tmp.path / "ps1_game.iso";
  std::vector<uint8_t> data(2352 * 40, 0);
  std::memcpy(data.data() + 0x1100, "PLAYSTATION", 11);
  testutil::write_bytes(iso, data);

  const std::string simd = make_mock_tool(tmp.path, "mock_chdman_simd");
  const std::string regular = make_mock_tool(tmp.path, "mock_chdman_regular");
  set_env("OPENROM_CHDMAN_SIMD", simd);
  set_env("OPENROM_CHDMAN", regular);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.simd = true;
  Converter converter;
  REQUIRE(converter.convert(job));
  if (ToolResolver::is_x86_64()) {
    const auto args = read_lines(tmp.path / "mock_chdman_simd_args.txt");
    CHECK_FALSE(args.empty());
    CHECK(testutil::fs::exists(tmp.path / "mock_chdman_simd_args.txt"));
  }
  unset_env("OPENROM_CHDMAN_SIMD");
  unset_env("OPENROM_CHDMAN");
}
#endif  // _WIN32
