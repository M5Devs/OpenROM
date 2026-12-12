#include "catch.hpp"

#include <cstring>
#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "test_util.h"

using namespace openrom;

TEST_CASE("NDS trim strips trailing 0xFF padding down to header ROM size") {
  testutil::TempDir tmp("nds_trim");
  std::vector<uint8_t> data(0x20000, 0xFF);
  data[0x10C] = 0x00;
  data[0x10D] = 0x00;
  data[0x10E] = 0x10;
  data[0x10F] = 0x00;
  const auto path = tmp.path / "game.nds";
  testutil::write_bytes(path, data);

  NdsTrimResult result = trim_nds(path.string(), (tmp.path / "out").string(), false);
  INFO("Error: " << result.error);
  REQUIRE(result.error.empty());
  CHECK(result.was_trimmed == true);
  CHECK(result.original_size == 0x20000);
  CHECK(result.trimmed_size == 0x1000);
  CHECK(testutil::read_bytes(tmp.path / "out" / "game.nds").size() == 0x1000);
}

TEST_CASE("NDS untrim restores padding back to header ROM size") {
  testutil::TempDir tmp("nds_untrim");
  std::vector<uint8_t> data(0x1000, 0xAA);
  data[0x10C] = 0x00;
  data[0x10D] = 0x00;
  data[0x10E] = 0x20;
  data[0x10F] = 0x00;
  const auto path = tmp.path / "game.nds";
  testutil::write_bytes(path, data);

  NdsTrimResult result = trim_nds(path.string(), (tmp.path / "out").string(), true);
  REQUIRE(result.error.empty());
  CHECK(result.was_trimmed == true);
  CHECK(result.original_size == 0x1000);
  CHECK(result.trimmed_size == 0x2000);
  const auto out = testutil::read_bytes(tmp.path / "out" / "game.nds");
  CHECK(out.size() == 0x2000);
  CHECK(out[0x1000] == 0xFF);
  CHECK(out[0x1FFF] == 0xFF);
}

TEST_CASE("NDS untrim on already-untrimmed file copies unchanged") {
  testutil::TempDir tmp("nds_untrim_idem");
  std::vector<uint8_t> data(0x2000, 0xAA);
  data[0x10C] = 0x00;
  data[0x10D] = 0x00;
  data[0x10E] = 0x20;
  data[0x10F] = 0x00;
  const auto path = tmp.path / "game.nds";
  testutil::write_bytes(path, data);

  NdsTrimResult result = trim_nds(path.string(), (tmp.path / "out").string(), true);
  REQUIRE(result.error.empty());
  CHECK(result.was_trimmed == false);
  CHECK(result.original_size == 0x2000);
  CHECK(result.trimmed_size == 0x2000);
}

TEST_CASE("NDS trim on already-trimmed file copies unchanged") {
  testutil::TempDir tmp("nds_trim_idem");
  std::vector<uint8_t> data(0x1000, 0xAA);
  data[0x10C] = 0x00;
  data[0x10D] = 0x00;
  data[0x10E] = 0x10;
  data[0x10F] = 0x00;
  const auto path = tmp.path / "game.nds";
  testutil::write_bytes(path, data);

  NdsTrimResult result = trim_nds(path.string(), (tmp.path / "out").string(), false);
  REQUIRE(result.error.empty());
  CHECK(result.was_trimmed == false);
  CHECK(result.original_size == 0x1000);
  CHECK(result.trimmed_size == 0x1000);
}

TEST_CASE("NDS trim rejects invalid ROM size field") {
  testutil::TempDir tmp("nds_invalid");
  std::vector<uint8_t> data(0x100, 0x00);
  const auto path = tmp.path / "game.nds";
  testutil::write_bytes(path, data);

  NdsTrimResult result = trim_nds(path.string(), (tmp.path / "out").string(), false);
  CHECK(result.was_trimmed == false);
  CHECK(!result.error.empty());
}

TEST_CASE("trim_nds round-trip: trim then untrim recovers padded size") {
  testutil::TempDir tmp("nds_roundtrip");
  std::vector<uint8_t> data(0x20000, 0xFF);
  data[0x10C] = 0x00;
  data[0x10D] = 0x00;
  data[0x10E] = 0x10;
  data[0x10F] = 0x00;
  const auto path = tmp.path / "game.nds";
  testutil::write_bytes(path, data);

  NdsTrimResult trimmed = trim_nds(path.string(), (tmp.path / "trimmed").string(), false);
  REQUIRE(trimmed.error.empty());
  CHECK(trimmed.trimmed_size == 0x1000);

  NdsTrimResult untrimmed =
      trim_nds(trimmed.output_path, (tmp.path / "untrimmed").string(), true);
  REQUIRE(untrimmed.error.empty());
  CHECK(untrimmed.trimmed_size == 4096);
}
