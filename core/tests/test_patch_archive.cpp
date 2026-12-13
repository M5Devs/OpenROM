#include "catch.hpp"

#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "miniz.h"
#include "patch_archive.h"
#include "patch_builder.h"
#include "patcher.h"
#include "test_util.h"
#include "tools.h"
#include "zip.h"

using namespace openrom;
using Bytes = std::vector<uint8_t>;

namespace {

namespace fs = std::filesystem;

Bytes sample_rom(size_t size = 4096) {
  Bytes data(size);
  for (size_t i = 0; i < size; ++i) {
    data[i] = static_cast<uint8_t>((i * 31 + 7) & 0xFF);
  }
  return data;
}

Bytes modified_rom(const Bytes& original) {
  Bytes data = original;
  for (size_t i = 100; i < 140 && i < data.size(); ++i) data[i] ^= 0x5A;
  if (data.size() > 2000) data[2000] = 0xAB;
  return data;
}

Bytes modified_rom_second(const Bytes& original) {
  Bytes data = original;
  for (size_t i = 300; i < 360 && i < data.size(); ++i) data[i] ^= 0xC3;
  if (data.size() > 2500) data[2500] = 0x7E;
  return data;
}

bool has_7z() {
  ToolResolver tools;
  return !tools.seven_zip().empty();
}

bool create_zip_with_entry(const fs::path& path, const std::string& name,
                           const Bytes& data) {
  mz_zip_archive archive{};
  if (!mz_zip_writer_init_file(&archive, path.string().c_str(), 0)) return false;
  const mz_bool added =
      mz_zip_writer_add_mem(&archive, name.c_str(), data.data(), data.size(),
                            MZ_NO_COMPRESSION);
  mz_zip_writer_finalize_archive(&archive);
  mz_zip_writer_end(&archive);
  return added != MZ_FALSE;
}

}  // namespace

TEST_CASE("archive paths are detected case-insensitively") {
  REQUIRE(is_archive_path("game.zip"));
  REQUIRE(is_archive_path("GAME.ZIP"));
  REQUIRE(is_archive_path("game.7z"));
  REQUIRE(is_archive_path("GAME.7Z"));
  REQUIRE_FALSE(is_archive_path("game.bin"));
  REQUIRE_FALSE(is_archive_path("game.tar.gz"));
  REQUIRE(is_zip_path("a.ZiP"));
  REQUIRE(is_7z_path("a.7Z"));
}

TEST_CASE("zip paths reject traversal and absolute entries") {
  REQUIRE_FALSE(is_safe_zip_path("../evil.bin"));
  REQUIRE_FALSE(is_safe_zip_path("roms/../../evil.bin"));
  REQUIRE_FALSE(is_safe_zip_path("/etc/passwd"));
  REQUIRE_FALSE(is_safe_zip_path("\\windows\\system32"));
  REQUIRE_FALSE(is_safe_zip_path("C:\\evil.bin"));
  REQUIRE_FALSE(is_safe_zip_path(""));
  REQUIRE(is_safe_zip_path("roms/game.bin"));
  REQUIRE(is_safe_zip_path("game.bin"));
  REQUIRE(is_safe_zip_path("a/b/c/d.bin"));
}

TEST_CASE("zip extraction refuses a Zip Slip entry") {
  testutil::TempDir dir("openrom_zipslip");
  const std::string escape_name =
      "../" + dir.path.filename().string() + "_escape.txt";
  const fs::path archive = dir.path / "evil.zip";
  const std::string payload = "escaped";
  REQUIRE(create_zip_with_entry(
      archive, escape_name,
      Bytes(payload.begin(), payload.end())));

  const fs::path output = dir.path / "out";
  std::string error;
  const bool ok = zip_extract_to_dir(archive.string(), output.string(), error);
  REQUIRE_FALSE(ok);
  REQUIRE_FALSE(error.empty());
  REQUIRE_FALSE(fs::exists(dir.path.parent_path() / (dir.path.filename().string() + "_escape.txt")));
}

TEST_CASE("apply_patch patches a ROM inside a .zip") {
  testutil::TempDir dir("openrom_patch_zip");
  const Bytes original = sample_rom();
  const Bytes modified = modified_rom(original);
  const fs::path original_path = dir.path / "original.bin";
  const fs::path modified_path = dir.path / "modified.bin";
  testutil::write_bytes(original_path, original);
  testutil::write_bytes(modified_path, modified);

  const fs::path patch_path = dir.path / "fix.bps";
  PatchBuildOptions options;
  PatchBuildResult built;
  REQUIRE(build_patch(original_path.string(), modified_path.string(),
                      patch_path.string(), "bps", options, built));

  const fs::path rom_zip = dir.path / "rom.zip";
  std::string error;
  REQUIRE(zip_create(rom_zip.string(),
                     {ZipEntry{"game.bin", false, false, original}}, error));

  const fs::path out_zip = dir.path / "rom_patched.zip";
  const PatchResult result = apply_patch(patch_path.string(), rom_zip.string(),
                                         out_zip.string(), false, nullptr);
  INFO(result.error);
  REQUIRE(result.success);

  const fs::path extract = dir.path / "extract";
  REQUIRE(zip_extract_to_dir(out_zip.string(), extract.string(), error));
  REQUIRE(testutil::read_bytes(extract / "game.bin") == modified);
}

TEST_CASE("apply_patch accepts a patch inside a .zip bundle") {
  testutil::TempDir dir("openrom_patch_bundle");
  const Bytes original = sample_rom();
  const Bytes modified = modified_rom(original);
  const fs::path original_path = dir.path / "original.bin";
  const fs::path modified_path = dir.path / "modified.bin";
  testutil::write_bytes(original_path, original);
  testutil::write_bytes(modified_path, modified);

  const fs::path patch_path = dir.path / "fix.bps";
  PatchBuildOptions options;
  PatchBuildResult built;
  REQUIRE(build_patch(original_path.string(), modified_path.string(),
                      patch_path.string(), "bps", options, built));

  const fs::path bundle = dir.path / "bundle.zip";
  std::string error;
  REQUIRE(zip_create(bundle.string(),
                     {ZipEntry{"patches/fix.bps", false, false,
                               testutil::read_bytes(patch_path)}},
                     error));

  const fs::path output = dir.path / "patched.bin";
  const PatchResult result = apply_patch(bundle.string(), original_path.string(),
                                         output.string(), false, nullptr);
  INFO(result.error);
  REQUIRE(result.success);
  REQUIRE(testutil::read_bytes(output) == modified);
}

TEST_CASE("patch_chain patches a ROM inside a .zip") {
  testutil::TempDir dir("openrom_chain_zip");
  const Bytes original = sample_rom();
  const Bytes modified = modified_rom(original);
  const fs::path original_path = dir.path / "original.bin";
  const fs::path modified_path = dir.path / "modified.bin";
  testutil::write_bytes(original_path, original);
  testutil::write_bytes(modified_path, modified);

  const fs::path patch_path = dir.path / "fix.bps";
  PatchBuildOptions options;
  PatchBuildResult built;
  REQUIRE(build_patch(original_path.string(), modified_path.string(),
                      patch_path.string(), "bps", options, built));

  const fs::path rom_zip = dir.path / "rom.zip";
  std::string error;
  REQUIRE(zip_create(rom_zip.string(),
                     {ZipEntry{"game.bin", false, false, original}}, error));

  const fs::path out_zip = dir.path / "chained.zip";
  PatchChainOptions chain;
  const PatchChainResult result =
      patch_chain(rom_zip.string(), {patch_path.string()}, out_zip.string(),
                  chain, nullptr);
  INFO(result.error);
  REQUIRE(result.success);

  const fs::path extract = dir.path / "extract";
  REQUIRE(zip_extract_to_dir(out_zip.string(), extract.string(), error));
  REQUIRE(testutil::read_bytes(extract / "game.bin") == modified);
}

TEST_CASE("apply_patch patches a ROM inside a .7z when 7-Zip is available") {
  if (!has_7z()) {
    SUCCEED("7-Zip is not available; skipping .7z round-trip");
    return;
  }
  testutil::TempDir dir("openrom_patch_7z");
  const Bytes original = sample_rom();
  const Bytes modified = modified_rom(original);
  const fs::path original_path = dir.path / "original.bin";
  const fs::path modified_path = dir.path / "modified.bin";
  testutil::write_bytes(original_path, original);
  testutil::write_bytes(modified_path, modified);

  const fs::path patch_path = dir.path / "fix.bps";
  PatchBuildOptions options;
  PatchBuildResult built;
  REQUIRE(build_patch(original_path.string(), modified_path.string(),
                      patch_path.string(), "bps", options, built));

  const fs::path src = dir.path / "src";
  fs::create_directories(src);
  testutil::write_bytes(src / "game.bin", original);
  const fs::path rom_7z = dir.path / "rom.7z";
  std::string error;
  REQUIRE(pack_directory_to_archive(src.string(), rom_7z.string(), error));

  const fs::path out_7z = dir.path / "patched.7z";
  const PatchResult result = apply_patch(patch_path.string(), rom_7z.string(),
                                         out_7z.string(), false, nullptr);
  INFO(result.error);
  REQUIRE(result.success);

  const fs::path extract = dir.path / "extract";
  REQUIRE(extract_archive_safe(out_7z.string(), extract.string(), error));
  REQUIRE(testutil::read_bytes(extract / "game.bin") == modified);
}

TEST_CASE("build_patch_batch builds one patch per modified ROM") {
  testutil::TempDir dir("openrom_batch");
  const Bytes original = sample_rom();
  const Bytes first = modified_rom(original);
  const Bytes second = modified_rom_second(original);
  const fs::path original_path = dir.path / "original.bin";
  testutil::write_bytes(original_path, original);
  const fs::path first_path = dir.path / "hack_a.bin";
  const fs::path second_path = dir.path / "hack_b.bin";
  testutil::write_bytes(first_path, first);
  testutil::write_bytes(second_path, second);

  const fs::path out_dir = dir.path / "patches";
  PatchBuildOptions options;
  PatchBuildBatchResult batch;
  REQUIRE(build_patch_batch(original_path.string(),
                            {first_path.string(), second_path.string()},
                            out_dir.string(), "bps", options, batch));
  REQUIRE(batch.built == 2);
  REQUIRE(batch.failed == 0);
  REQUIRE(batch.items.size() == 2);
  REQUIRE(fs::exists(out_dir / "hack_a.bps"));
  REQUIRE(fs::exists(out_dir / "hack_b.bps"));

  const fs::path output = dir.path / "patched.bin";
  const PatchResult applied =
      apply_patch((out_dir / "hack_a.bps").string(), original_path.string(),
                  output.string(), false, nullptr);
  INFO(applied.error);
  REQUIRE(applied.success);
  REQUIRE(testutil::read_bytes(output) == first);
}

TEST_CASE("patch_output_path honours naming modes") {
  const fs::path suffix =
      patch_output_path("/roms/Game (USA).sfc", "/patches/fix.ips", "suffix");
  REQUIRE(suffix.filename().string() == "Game (USA)_patched.sfc");
  REQUIRE(suffix.parent_path().filename().string() == "roms");

  const fs::path patched =
      patch_output_path("/roms/Game (USA).sfc", "/patches/fix.ips", "patched");
  REQUIRE(patched.filename().string() == "Game (USA) (patched).sfc");

  const fs::path after_patch =
      patch_output_path("/roms/Game (USA).sfc", "/patches/fix.ips", "patch");
  REQUIRE(after_patch.filename().string() == "fix.sfc");
  REQUIRE(after_patch.parent_path().filename().string() == "roms");
}
