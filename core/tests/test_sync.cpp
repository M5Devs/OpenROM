#include "catch.hpp"

#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "sync.h"
#include "test_util.h"

using namespace openrom;

namespace {

std::vector<uint8_t> ps2_iso() {
  std::vector<uint8_t> data(0x9000, 0);
  std::memcpy(data.data() + 0x8000, "PLAYSTATION", 11);
  return data;
}

std::vector<uint8_t> generic_bin() {
  return std::vector<uint8_t>(2048, 0);
}

}  // namespace

TEST_CASE("sync plans a PCSX2 CHD conversion") {
  testutil::TempDir src("sync_src");
  testutil::TempDir dst("sync_dst");
  testutil::write_bytes(src.path / "ps2_game.iso", ps2_iso());

  SyncOptions options;
  options.source_folder = src.path.string();
  options.target_folder = dst.path.string();
  options.preset = "pcsx2";
  options.dry_run = true;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  REQUIRE(result.items.size() == 1);
  CHECK(result.items[0].format == "CHD");
  CHECK(result.items[0].action == "convert");
  CHECK(result.items[0].destination_path.find("ps2_game.chd") !=
        std::string::npos);
  CHECK(result.required_bytes > 0);
  CHECK_FALSE(path_exists(from_utf8(result.items[0].destination_path)));
}

TEST_CASE("sync skips files already present on the target") {
  testutil::TempDir src("sync_skip_src");
  testutil::TempDir dst("sync_skip_dst");
  testutil::write_bytes(src.path / "ps2_game.iso", ps2_iso());
  testutil::write_bytes(dst.path / "ps2_game.chd", {1, 2, 3});

  SyncOptions options;
  options.source_folder = src.path.string();
  options.target_folder = dst.path.string();
  options.preset = "pcsx2";
  options.dry_run = true;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  REQUIRE(result.items.size() == 1);
  CHECK(result.items[0].action == "skip");
  CHECK(result.items[0].reason == "already-present");
  CHECK(result.required_bytes == 0);
}

TEST_CASE("sync copies files with no recommended conversion") {
  testutil::TempDir src("sync_copy_src");
  testutil::TempDir dst("sync_copy_dst");
  testutil::write_bytes(src.path / "unknown.bin", generic_bin());

  SyncOptions options;
  options.source_folder = src.path.string();
  options.target_folder = dst.path.string();
  options.dry_run = false;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  REQUIRE(result.items.size() == 1);
  CHECK(result.items[0].action == "copy");
  CHECK(result.copied == 1);
  CHECK(path_exists(from_utf8(result.items[0].destination_path)));
}

TEST_CASE("sync honours EmuDeck console folders") {
  testutil::TempDir src("sync_emudeck_src");
  testutil::TempDir dst("sync_emudeck_dst");
  testutil::write_bytes(src.path / "ps2_game.iso", ps2_iso());

  SyncOptions options;
  options.source_folder = src.path.string();
  options.target_folder = dst.path.string();
  options.frontend = "emudeck";
  options.preset = "emudeck";
  options.dry_run = true;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  REQUIRE(result.items.size() == 1);
  CHECK(result.items[0].destination_path.find("ps2") != std::string::npos);
}

TEST_CASE("sync prefers the RetroAchievements-selected edition") {
  testutil::TempDir src("sync_ra_src");
  testutil::TempDir dst("sync_ra_dst");
  testutil::write_bytes(src.path / "Game (USA).iso", ps2_iso());
  testutil::write_bytes(src.path / "Game (Japan).iso", ps2_iso());

  SyncOptions options;
  options.source_folder = src.path.string();
  options.target_folder = dst.path.string();
  options.preset = "pcsx2";
  options.prefer_retroachievements = true;
  options.preferred_paths = {(src.path / "Game (Japan).iso").string()};
  options.dry_run = true;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  REQUIRE(result.items.size() == 2);
  int kept = 0;
  int skipped = 0;
  for (const auto& item : result.items) {
    if (item.action == "skip") ++skipped;
    else ++kept;
    if (item.source_path.find("Japan") != std::string::npos) {
      CHECK(item.action != "skip");
    }
  }
  CHECK(kept == 1);
  CHECK(skipped == 1);
}

TEST_CASE("sync verifies a copy before deleting the source") {
  testutil::TempDir src("sync_copy_delete_src");
  testutil::TempDir dst("sync_copy_delete_dst");
  const auto source = src.path / "unknown.bin";
  testutil::write_bytes(source, generic_bin());

  SyncOptions options;
  options.source_folder = src.path.string();
  options.target_folder = dst.path.string();
  options.verify_after = true;
  options.delete_source = true;
  options.dry_run = false;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  CHECK(result.copied == 1);
  CHECK_FALSE(path_exists(source));
  REQUIRE(result.items.size() == 1);
  CHECK(path_exists(from_utf8(result.items[0].destination_path)));
}

TEST_CASE("sync does not recurse into the target folder") {
  testutil::TempDir root("sync_nested");
  const auto source = root.path / "source";
  const auto target = source / "sd";
  std::error_code ec;
  testutil::fs::create_directories(target, ec);
  testutil::write_bytes(source / "unknown.bin", generic_bin());

  SyncOptions options;
  options.source_folder = source.string();
  options.target_folder = target.string();
  options.dry_run = false;
  const SyncResult result = sync_handheld(options);

  REQUIRE(result.success);
  CHECK(result.scanned == 1);
  CHECK(result.copied == 1);
  CHECK_FALSE(path_exists(target / "sd" / "unknown.bin"));
}
