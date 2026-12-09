#include "catch.hpp"

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "test_util.h"

using namespace openrom;

namespace {

void put_field(std::vector<uint8_t>& data, size_t offset, const std::string& value,
               size_t length) {
  std::vector<uint8_t> padded(length, 0x20);
  std::memcpy(padded.data(), value.data(),
              std::min(value.size(), padded.size()));
  std::memcpy(data.data() + offset, padded.data(), length);
}

std::vector<uint8_t> make_ipbin() {
  std::vector<uint8_t> data(2048, 0x20);
  put_field(data, 0x00, "SEGA SEGAKATANA", 16);
  put_field(data, 0x10, "SEGA ENTERPRISES", 16);
  put_field(data, 0x20, "T-12345", 10);
  put_field(data, 0x2A, "V1.000", 6);
  put_field(data, 0x30, "20240101", 8);
  put_field(data, 0x38, "1ST_READ", 8);
  put_field(data, 0x40, "00000000", 8);
  put_field(data, 0x50, "JUE", 8);
  put_field(data, 0x58, "00000000", 8);
  put_field(data, 0x60, "SONIC", 16);
  put_field(data, 0x70, "ADVENTURE", 16);
  return data;
}

}  // namespace

TEST_CASE("readIpbin decodes all fields and regions") {
  testutil::TempDir tmp("ipbin_read");
  const auto path = tmp.path / "IP.BIN";
  testutil::write_bytes(path, make_ipbin());

  const auto info = read_ipbin(to_utf8(path));
  CHECK(info.hardware_id == "SEGA SEGAKATANA");
  CHECK(info.maker_id == "SEGA ENTERPRISES");
  CHECK(info.product_number == "T-12345");
  CHECK(info.product_version == "V1.000");
  CHECK(info.release_date == "20240101");
  CHECK(info.boot_filename == "1ST_READ");
  CHECK(info.software_type == "00000000");
  CHECK(info.region_code == "JUE");
  CHECK(info.peripherals == "00000000");
  CHECK(info.product_name == "SONIC");
  CHECK(info.product_name_2 == "ADVENTURE");
  CHECK(info.regions ==
        std::vector<std::string>({"Japan", "USA", "Europe"}));
  CHECK(info.raw.size() == 2048);
}

TEST_CASE("region free and VGA edits round trip through writeIpbin") {
  testutil::TempDir tmp("ipbin_write");
  const auto input = tmp.path / "IP.BIN";
  const auto output = tmp.path / "IP_OUT.BIN";
  testutil::write_bytes(input, make_ipbin());

  auto info = read_ipbin(to_utf8(input));
  set_region_free(info);
  set_vga_enabled(info);
  CHECK(info.regions ==
        std::vector<std::string>({"Japan", "USA", "Europe"}));
  CHECK(info.peripherals == "00000010");
  write_ipbin(info, to_utf8(output));

  const auto written = read_ipbin(to_utf8(output));
  CHECK(written.region_code == "JUE");
  CHECK(written.peripherals == "00000010");
  CHECK(written.product_name == "SONIC");
}

TEST_CASE("Latin-1 product names round trip without loss") {
  testutil::TempDir tmp("ipbin_latin1");
  const auto input = tmp.path / "IP.BIN";
  const auto output = tmp.path / "IP_OUT.BIN";
  auto data = make_ipbin();
  put_field(data, 0x60, "POK\xE9MON", 16);
  testutil::write_bytes(input, data);

  const auto info = read_ipbin(to_utf8(input));
  CHECK(info.product_name == "POK\xC3\xA9MON");
  write_ipbin(info, to_utf8(output));

  const auto written = testutil::read_bytes(output);
  CHECK(written[0x60 + 3] == 0xE9);
}

TEST_CASE("readIpbin rejects a non Dreamcast image") {
  testutil::TempDir tmp("ipbin_invalid");
  const auto path = tmp.path / "bad.bin";
  testutil::write_bytes(path, std::vector<uint8_t>(2048, 0x20));
  try {
    read_ipbin(to_utf8(path));
    FAIL("expected a runtime_error");
  } catch (const std::runtime_error& error) {
    CHECK(std::string(error.what()).find("Not a valid Dreamcast IP.BIN") !=
          std::string::npos);
  }
}
