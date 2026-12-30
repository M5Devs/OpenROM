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

std::string make_mock_output_tool(const testutil::fs::path& dir,
                                  const std::string& name,
                                  bool fail_verify) {
  const auto args_file = dir / (name + "_args.txt");
  const auto script = dir / name;
  std::ofstream out(script, std::ios::binary | std::ios::trunc);
  out << "#!/bin/sh\n";
  if (fail_verify) {
    out << "if [ \"$1\" = \"verify\" ]; then exit 1; fi\n";
  }
  out << "in=\"\"\nout=\"\"\nprev=\"\"\n"
         "for a in \"$@\"; do\n"
         "  if [ \"$prev\" = \"-o\" ]; then out=\"$a\"; fi\n"
         "  if [ \"$prev\" = \"-i\" ]; then in=\"$a\"; fi\n"
         "  prev=\"$a\"\n"
         "done\n"
         "if [ -z \"$in\" ] && [ -n \"$1\" ] && [ \"${1#-}\" = \"$1\" ]; then in=\"$1\"; fi\n"
         "printf '%s\\n' \"$@\" >> \"" << args_file.string() << "\"\n"
         "if [ -n \"$out\" ]; then mkdir -p \"$(dirname \"$out\")\"; : > \"$out\"; fi\n"
         "exit 0\n";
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

std::string joined(const std::vector<std::string>& values) {
  std::string result;
  for (const auto& value : values) result += value + "\n";
  return result;
}

std::string make_mock_verbose_chdman(const testutil::fs::path& dir) {
  const auto script = dir / "mock_chdman_log";
  std::ofstream out(script, std::ios::binary | std::ios::trunc);
  out << "#!/bin/sh\n"
         "if [ \"$1\" = \"verify\" ]; then\n"
         "  echo 'Raw SHA1 verification successful'\n"
         "  exit 0\n"
         "fi\n"
         "echo 'Creating CHD from source'\n"
         "echo 'warning: sample stderr line' >&2\n"
         "out=\"\"\n"
         "prev=\"\"\n"
         "for a in \"$@\"; do\n"
         "  if [ \"$prev\" = \"-o\" ]; then out=\"$a\"; fi\n"
         "  prev=\"$a\"\n"
         "done\n"
         "if [ -n \"$out\" ]; then printf 'fake-chd-data' > \"$out\"; fi\n"
         "exit 0\n";
  out.close();
  std::error_code ec;
  testutil::fs::permissions(script,
                            testutil::fs::perms::owner_exec |
                                testutil::fs::perms::group_exec |
                                testutil::fs::perms::others_exec,
                            testutil::fs::perm_options::add, ec);
  return script.string();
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

TEST_CASE("CISO routes GameCube/Wii through nintool") {
  testutil::TempDir tmp("converter_ciso_wii");
  const std::string nintool = make_mock_tool(tmp.path, "mock_nintool");
  set_env("OPENROM_NINTOOL", nintool);

  const auto iso = tmp.path / "wii_game.iso";
  std::vector<uint8_t> iso_data(0x9000, 0);
  const uint32_t gc_magic = 0xC2339F3D;
  iso_data[0x1C] = static_cast<uint8_t>(gc_magic >> 24);
  iso_data[0x1D] = static_cast<uint8_t>(gc_magic >> 16);
  iso_data[0x1E] = static_cast<uint8_t>(gc_magic >> 8);
  iso_data[0x1F] = static_cast<uint8_t>(gc_magic);
  testutil::write_bytes(iso, iso_data);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CISO";
  Converter converter;
  REQUIRE(converter.convert(job));
  const auto args = read_lines(tmp.path / "mock_nintool_args.txt");
  CHECK(contains(args, "convert"));
  CHECK(openrom::get_extension(args.back()) == "ciso");

  ConversionJob back;
  back.filepath = (tmp.path / "wii_game.ciso").string();
  back.output_dir = tmp.path.string();
  back.target_format = "ISO";
  std::vector<uint8_t> ciso_data(2048, 0);
  std::memcpy(ciso_data.data(), "CISO", 4);
  const uint32_t wii_block = 0x200000;
  std::memcpy(ciso_data.data() + 4, &wii_block, 4);
  testutil::write_bytes(tmp.path / "wii_game.ciso", ciso_data);
  REQUIRE(converter.convert(back));
  const auto back_args = read_lines(tmp.path / "mock_nintool_args.txt");
  CHECK(contains(back_args, "convert"));
  CHECK(openrom::get_extension(back_args.back()) == "iso");
  unset_env("OPENROM_NINTOOL");
}

TEST_CASE("CISO routes PSP/PS2 through maxcso with a .ciso extension") {
  testutil::TempDir tmp("converter_ciso_psp");
  const std::string maxcso = make_mock_tool(tmp.path, "mock_maxcso_ciso");
  set_env("OPENROM_MAXCSO", maxcso);

  const auto iso = tmp.path / "ps2_game.iso";
  std::vector<uint8_t> iso_data(0x9000, 0);
  std::memcpy(iso_data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(iso, iso_data);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CISO";
  Converter converter;
  REQUIRE(converter.convert(job));
  auto args = read_lines(tmp.path / "mock_maxcso_ciso_args.txt");
  CHECK(contains(args, "--block=2048"));
  CHECK_FALSE(contains(args, "--decompress"));
  CHECK(openrom::get_extension(args.back()) == "ciso");

  const auto ciso = tmp.path / "psp_game.ciso";
  std::vector<uint8_t> ciso_data(2048, 0);
  std::memcpy(ciso_data.data(), "CISO", 4);
  const uint32_t psp_header = 0x18;
  const uint32_t psp_block = 2048;
  std::memcpy(ciso_data.data() + 4, &psp_header, 4);
  std::memcpy(ciso_data.data() + 12, &psp_block, 4);
  ciso_data[16] = 1;
  testutil::write_bytes(ciso, ciso_data);

  ConversionJob back;
  back.filepath = ciso.string();
  back.output_dir = tmp.path.string();
  back.target_format = "ISO";
  REQUIRE(converter.convert(back));
  args = read_lines(tmp.path / "mock_maxcso_ciso_args.txt");
  CHECK(contains(args, "--decompress"));
  CHECK(openrom::get_extension(args.back()) == "iso");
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

TEST_CASE("conversion logs route, command, output, size and verify status") {
  testutil::TempDir tmp("converter_detailed_log");
  const auto iso = tmp.path / "ps2_game.iso";
  std::vector<uint8_t> data(0x9000, 0);
  std::memcpy(data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(iso, data);
  const std::string mock = make_mock_verbose_chdman(tmp.path);
  set_env("OPENROM_CHDMAN", mock);

  std::vector<std::string> logs;
  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.media = "dvd";
  job.verify_after = true;
  Converter converter(nullptr, [&](const std::string& line) {
    logs.push_back(line);
  });
  REQUIRE(converter.convert(job));
  CHECK(job.status == "Done");
  CHECK(job.original_size == static_cast<int64_t>(data.size()));
  CHECK(job.output_size == 13);

  const std::string text = joined(logs);
  CHECK(text.find("[ROUTE] ISO -> CHD") != std::string::npos);
  CHECK(text.find("[CMD]") != std::string::npos);
  CHECK(text.find("mock_chdman_log createdvd") != std::string::npos);
  CHECK(text.find("Creating CHD from source") != std::string::npos);
  CHECK(text.find("[stderr] warning: sample stderr line") != std::string::npos);
  CHECK(text.find("[OUTPUT] " + (tmp.path / "ps2_game.chd").string()) !=
        std::string::npos);
  CHECK(text.find("[SIZE] Input 36.0 KB -> Output 13.0 B") != std::string::npos);
  CHECK(text.find("[VERIFY] Verify passed") != std::string::npos);
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("CUE conversion reports paired BIN size and route") {
  testutil::TempDir tmp("converter_cue_size");
  const auto bin = tmp.path / "game.bin";
  std::vector<uint8_t> data(2352 * 40, 0);
  std::memcpy(data.data() + 0x1100, "PLAYSTATION", 11);
  testutil::write_bytes(bin, data);
  const auto cue = tmp.path / "game.cue";
  const std::string cue_text =
      "FILE \"game.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n";
  {
    std::ofstream out(cue, std::ios::binary | std::ios::trunc);
    out << cue_text;
  }
  const std::string mock = make_mock_verbose_chdman(tmp.path);
  set_env("OPENROM_CHDMAN", mock);

  std::vector<std::string> logs;
  ConversionJob job;
  job.filepath = cue.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.media = "cd";
  Converter converter(nullptr, [&](const std::string& line) {
    logs.push_back(line);
  });
  REQUIRE(converter.convert(job));
  CHECK(job.original_size ==
        static_cast<int64_t>(data.size() + cue_text.size()));
  CHECK(joined(logs).find("[ROUTE] CUE -> CHD") != std::string::npos);
  CHECK(joined(logs).find("[SIZE] Input 91.9 KB") != std::string::npos);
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

#ifndef _WIN32
TEST_CASE("verify-after checks the output but preserves the source") {
  testutil::TempDir tmp("converter_verify_after");
  const auto iso = tmp.path / "ps2_game.iso";
  std::vector<uint8_t> data(0x9000, 0);
  std::memcpy(data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(iso, data);
  const std::string mock = make_mock_output_tool(tmp.path, "mock_chdman_ok", false);
  set_env("OPENROM_CHDMAN", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.media = "dvd";
  job.verify_after = true;
  Converter converter;
  REQUIRE(converter.convert(job));
  CHECK(testutil::fs::exists(iso));
  const auto args = read_lines(tmp.path / "mock_chdman_ok_args.txt");
  CHECK(contains(args, "verify"));
  CHECK(contains(args, "-i"));
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("delete-source removes the source after verification") {
  testutil::TempDir tmp("converter_delete_ok");
  const auto iso = tmp.path / "ps2_game.iso";
  std::vector<uint8_t> data(0x9000, 0);
  std::memcpy(data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(iso, data);
  const std::string mock =
      make_mock_output_tool(tmp.path, "mock_chdman_delete_ok", false);
  set_env("OPENROM_CHDMAN", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.media = "dvd";
  job.delete_source = true;
  Converter converter;
  REQUIRE(converter.convert(job));
  CHECK_FALSE(testutil::fs::exists(iso));
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("failed verification preserves the source") {
  testutil::TempDir tmp("converter_verify_fail");
  const auto iso = tmp.path / "ps2_game.iso";
  std::vector<uint8_t> data(0x9000, 0);
  std::memcpy(data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(iso, data);
  const std::string mock =
      make_mock_output_tool(tmp.path, "mock_chdman_bad", true);
  set_env("OPENROM_CHDMAN", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.media = "dvd";
  job.verify_after = true;
  std::vector<std::string> logs;
  Converter converter(nullptr, [&](const std::string& line) {
    logs.push_back(line);
  });
  CHECK_FALSE(converter.convert(job));
  CHECK(job.status == "Failed");
  CHECK(testutil::fs::exists(iso));
  CHECK(joined(logs).find("[VERIFY] Verify failed") != std::string::npos);
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("delete-source implies verification") {
  testutil::TempDir tmp("converter_delete_verify");
  const auto iso = tmp.path / "ps2_game.iso";
  std::vector<uint8_t> data(0x9000, 0);
  std::memcpy(data.data() + 0x8000, "PLAYSTATION", 11);
  testutil::write_bytes(iso, data);
  const std::string mock =
      make_mock_output_tool(tmp.path, "mock_chdman_delete_bad", true);
  set_env("OPENROM_CHDMAN", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CHD";
  job.media = "dvd";
  job.delete_source = true;
  Converter converter;
  CHECK_FALSE(converter.convert(job));
  CHECK(testutil::fs::exists(iso));
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("nintool verify runs for RVZ and uses zstd:5") {
  testutil::TempDir tmp("converter_nintool_verify");
  const auto iso = tmp.path / "wii_game.iso";
  std::vector<uint8_t> data(0x9000, 0);
  const uint32_t gc_magic = 0xC2339F3D;
  data[0x1C] = static_cast<uint8_t>(gc_magic >> 24);
  data[0x1D] = static_cast<uint8_t>(gc_magic >> 16);
  data[0x1E] = static_cast<uint8_t>(gc_magic >> 8);
  data[0x1F] = static_cast<uint8_t>(gc_magic);
  testutil::write_bytes(iso, data);
  const std::string mock = make_mock_output_tool(tmp.path, "mock_nintool_ok", false);
  set_env("OPENROM_NINTOOL", mock);

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "RVZ";
  job.verify_after = true;
  job.delete_source = true;
  Converter converter;
  REQUIRE(converter.convert(job));
  CHECK_FALSE(testutil::fs::exists(iso));
  const auto args = read_lines(tmp.path / "mock_nintool_ok_args.txt");
  CHECK(contains(args, "verify"));
  CHECK(contains(args, "zstd:5"));
  unset_env("OPENROM_NINTOOL");
}

TEST_CASE("CSO verification compares decompressed SHA-256 before deleting") {
  testutil::TempDir tmp("converter_cso_verify");
  const auto iso = tmp.path / "psp_game.iso";
  testutil::write_bytes(iso, std::vector<uint8_t>(2048, 0x42));
  const auto args_file = tmp.path / "mock_maxcso_ok_args.txt";
  const auto script = tmp.path / "mock_maxcso_ok";
  std::ofstream out(script, std::ios::binary | std::ios::trunc);
  out << "#!/bin/sh\n"
         "printf '%s\\n' \"$@\" >> \"" << args_file.string() << "\"\n"
         "if [ \"$1\" = \"--decompress\" ]; then\n"
         "  cp \"$2\" \"$4\"\n"
         "else\n"
         "  cp \"$3\" \"$5\"\n"
         "fi\n"
         "exit 0\n";
  out.close();
  std::error_code ec;
  testutil::fs::permissions(script,
                            testutil::fs::perms::owner_exec |
                                testutil::fs::perms::group_exec |
                                testutil::fs::perms::others_exec,
                            testutil::fs::perm_options::add, ec);
  set_env("OPENROM_MAXCSO", script.string());

  ConversionJob job;
  job.filepath = iso.string();
  job.output_dir = tmp.path.string();
  job.target_format = "CSO";
  job.verify_after = true;
  job.delete_source = true;
  Converter converter;
  REQUIRE(converter.convert(job));
  CHECK_FALSE(testutil::fs::exists(iso));
  const auto args = read_lines(args_file);
  CHECK(contains(args, "--decompress"));
  unset_env("OPENROM_MAXCSO");
}

#endif  // _WIN32
