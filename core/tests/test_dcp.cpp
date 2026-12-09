#include "catch.hpp"

#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "dcp.h"
#include "zip_test_util.h"
#include "test_util.h"
#include "zip.h"

using namespace openrom;

namespace {

void write_text(const testutil::fs::path& path, const std::string& text) {
  testutil::fs::create_directories(path.parent_path());
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  out << text;
}

std::string read_text(const testutil::fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}

void make_malicious_zip(const testutil::fs::path& path,
                        const std::string& entry_name) {
  const std::vector<uint8_t> payload = {'m', 'a', 'l', 'i', 'c', 'i', 'o', 'u', 's'};
  testutil::write_raw_zip_entry(path, entry_name, payload);
}

}  // namespace

TEST_CASE("DCP builder emits expected entries and skips unchanged files") {
  testutil::TempDir tmp("dcp_builder");
  const auto original = tmp.path / "orig";
  const auto modified = tmp.path / "mod";
  const auto dcp = tmp.path / "patch.dcp";
  write_text(original / "bootsector" / "IP.BIN", "ORIGINAL_BOOTSECTOR_IPBIN_HEADER_12345");
  write_text(original / "1ST_READ.BIN", "ORIGINAL_GAME_CODE_ABCDEF");
  write_text(original / "DATA" / "CONFIG.TXT", "SAME_CONFIG_DATA");
  write_text(modified / "bootsector" / "IP.BIN", "MODIFIED_BOOTSECTOR_IPBIN_HEADER_67890");
  write_text(modified / "1ST_READ.BIN", "MODIFIED_GAME_CODE_XYZ123");
  write_text(modified / "DATA" / "CONFIG.TXT", "SAME_CONFIG_DATA");
  write_text(modified / "DATA" / "NEWFILE.BIN", "NEW_FILE_ADDED_VERBATIM");

  const DcpResult built = dcp_build(original.string(), modified.string(),
                                    dcp.string(), false);
  INFO(built.error);
  REQUIRE(built.success);

  std::vector<ZipEntry> entries;
  std::string error;
  REQUIRE(zip_list(dcp.string(), entries, error));
  std::vector<std::string> names;
  for (const auto& entry : entries) names.push_back(entry.name);
  CHECK(std::find(names.begin(), names.end(), "bootsector/IP.BIN") != names.end());
  CHECK(std::find(names.begin(), names.end(), "1ST_READ.BIN") != names.end());
  CHECK(std::find(names.begin(), names.end(), "DATA/NEWFILE.BIN") != names.end());
  CHECK(std::find(names.begin(), names.end(), "DATA/CONFIG.TXT") == names.end());
}

TEST_CASE("DCP builder and patcher round-trip") {
  testutil::TempDir tmp("dcp_roundtrip");
  const auto original = tmp.path / "orig";
  const auto modified = tmp.path / "mod";
  const auto output = tmp.path / "output";
  const auto dcp = tmp.path / "patch.dcp";
  write_text(original / "bootsector" / "IP.BIN", "ORIGINAL_IPBIN");
  write_text(original / "1ST_READ.BIN", "ORIGINAL_GAME");
  write_text(original / "DATA" / "CONFIG.TXT", "SAME_CONFIG");
  write_text(modified / "bootsector" / "IP.BIN", "MODIFIED_IPBIN");
  write_text(modified / "1ST_READ.BIN", "MODIFIED_GAME");
  write_text(modified / "DATA" / "CONFIG.TXT", "SAME_CONFIG");
  write_text(modified / "DATA" / "NEWFILE.BIN", "NEW_FILE");

  REQUIRE(dcp_build(original.string(), modified.string(), dcp.string(), false).success);
  const DcpResult applied = dcp_apply(dcp.string(), original.string(),
                                      output.string(), false);
  INFO(applied.error);
  REQUIRE(applied.success);
  CHECK(read_text(output / "IP.BIN") == "MODIFIED_IPBIN");
  CHECK(read_text(output / "1ST_READ.BIN") == "MODIFIED_GAME");
  CHECK(read_text(output / "DATA" / "CONFIG.TXT") == "SAME_CONFIG");
  CHECK(read_text(output / "DATA" / "NEWFILE.BIN") == "NEW_FILE");
}

TEST_CASE("DCP patcher rejects Zip Slip entries") {
  testutil::TempDir tmp("dcp_zipslip");
  const auto disc = tmp.path / "disc";
  const auto output = tmp.path / "output";
  testutil::fs::create_directories(disc);
  write_text(disc / "track01.bin", "dummy track data");
  const auto dcp = tmp.path / "malicious.dcp";
  make_malicious_zip(dcp, "../evil.txt");

  const DcpResult result = dcp_apply(dcp.string(), disc.string(),
                                     output.string(), false);
  CHECK_FALSE(result.success);
  CHECK(result.error.find("Malicious archive entry") != std::string::npos);
  CHECK_FALSE(testutil::fs::exists(tmp.path / "evil.txt"));
}

TEST_CASE("DCP patcher rejects an output directory inside the source disc") {
  testutil::TempDir tmp("dcp_output_inside");
  const auto disc = tmp.path / "disc";
  testutil::fs::create_directories(disc);
  const auto dcp = tmp.path / "empty.dcp";
  std::vector<ZipEntry> entries;
  std::string error;
  REQUIRE(zip_create(dcp.string(), entries, error));

  const DcpResult result = dcp_apply(dcp.string(), disc.string(),
                                     (disc / "patched").string(), false);
  CHECK_FALSE(result.success);
  CHECK(result.error.find("outside the source disc") != std::string::npos);
  CHECK_FALSE(testutil::fs::exists(disc / "patched"));
}
