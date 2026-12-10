#include "catch.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "openrom.h"
#include "patch_builder.h"
#include "patcher.h"
#include "test_util.h"

using namespace openrom;
using Bytes = std::vector<uint8_t>;

namespace {

Bytes make_original(size_t size) {
  Bytes data(size);
  for (size_t i = 0; i < size; ++i) {
    data[i] = static_cast<uint8_t>((i * 7 + 3) & 0xFF);
  }
  return data;
}

Bytes modify(const Bytes& original, size_t offset, size_t length) {
  Bytes modified = original;
  for (size_t i = 0; i < length; ++i) {
    modified[offset + i] ^= 0x5A;
  }
  return modified;
}

void round_trip(const std::string& format, const std::string& extension,
                const Bytes& original, const Bytes& modified,
                ToolResolver* resolver = nullptr) {
  testutil::TempDir tmp("patch_builder_" + format);
  const auto original_path = tmp.path / "original.bin";
  const auto modified_path = tmp.path / "modified.bin";
  const auto patch_path = tmp.path / ("patch." + extension);
  const auto output_path = tmp.path / "output.bin";
  testutil::write_bytes(original_path, original);
  testutil::write_bytes(modified_path, modified);

  PatchBuildResult built;
  REQUIRE(build_patch(original_path.string(), modified_path.string(),
                      patch_path.string(), format, PatchBuildOptions{}, built,
                      nullptr, nullptr, resolver));
  INFO(built.error);
  CHECK(built.success);
  CHECK_FALSE(built.format.empty());
  CHECK(testutil::fs::exists(patch_path));
  CHECK(testutil::fs::exists(testutil::fs::path(patch_path.string() + ".json")));

  const PatchResult applied =
      apply_patch(patch_path.string(), original_path.string(),
                  output_path.string(), false, resolver);
  INFO(applied.error);
  REQUIRE(applied.success);
  CHECK(testutil::read_bytes(output_path) == modified);
}

void progress_callback(double, void* user_data) {
  ++*static_cast<int*>(user_data);
}

}  // namespace

TEST_CASE("Native IPS builder round-trip") {
  const Bytes original = make_original(1000);
  round_trip("IPS", "ips", original, modify(original, 100, 10));
}

TEST_CASE("Native IPS32 builder round-trip") {
  const Bytes original = make_original(1500);
  round_trip("IPS32", "ips32", original, modify(original, 300, 15));
}

TEST_CASE("Native IPS builder handles size changes") {
  const Bytes original = make_original(1000);
  const Bytes shorter(original.begin(), original.begin() + 800);
  Bytes longer = original;
  longer.insert(longer.end(), {'A', 'P', 'P', 'E', 'N', 'D'});
  round_trip("IPS", "ips", original, shorter);
  round_trip("IPS", "ips", original, longer);
  round_trip("IPS", "ips", original, original);
}

TEST_CASE("Native IPS32 builder handles size changes") {
  const Bytes original = make_original(1500);
  const Bytes shorter(original.begin(), original.begin() + 900);
  Bytes longer = original;
  longer.insert(longer.end(), {'A', 'P', 'P', 'E', 'N', 'D'});
  round_trip("IPS32", "ips32", original, shorter);
  round_trip("IPS32", "ips32", original, longer);
}

TEST_CASE("Native BPS builder round-trip") {
  const Bytes original = make_original(2000);
  round_trip("BPS", "bps", original, modify(original, 500, 20));
}

TEST_CASE("Native BPS builder handles size changes") {
  const Bytes original = make_original(2000);
  const Bytes shorter(original.begin(), original.begin() + 1200);
  Bytes longer = original;
  longer.insert(longer.end(), {'A', 'P', 'P', 'E', 'N', 'D'});
  round_trip("BPS", "bps", original, shorter);
  round_trip("BPS", "bps", original, longer);
}

TEST_CASE("Native UPS builder handles size changes") {
  const Bytes original = make_original(2000);
  const Bytes shorter(original.begin(), original.begin() + 1200);
  Bytes longer = original;
  longer.insert(longer.end(), {'A', 'P', 'P', 'E', 'N', 'D'});
  round_trip("UPS", "ups", original, shorter);
  round_trip("UPS", "ups", original, longer);
}

TEST_CASE("Native UPS builder round-trip") {
  const Bytes original = make_original(3000);
  round_trip("UPS", "ups", original, modify(original, 1200, 25));
}

TEST_CASE("Native PPF3 builder round-trip") {
  const Bytes original = make_original(2000);
  round_trip("PPF3", "ppf", original, modify(original, 200, 15));
}

TEST_CASE("Native EBP builder round-trip") {
  const Bytes original = make_original(800);
  round_trip("EBP", "ebp", original, modify(original, 200, 8));
}

TEST_CASE("Native APS GBA builder round-trip") {
  const Bytes original = make_original(70000);
  round_trip("APS (GBA)", "aps", original, modify(original, 1000, 30));
}

TEST_CASE("Native APS N64 builder round-trip") {
  Bytes original = make_original(1024);
  original[0] = 0x80;
  original[0x3C] = 0x4E;
  original[0x3D] = 0x36;
  original[0x3E] = 0x45;
  for (int i = 0; i < 8; ++i) {
    original[0x10 + static_cast<size_t>(i)] = static_cast<uint8_t>(i + 1);
  }
  round_trip("APS (N64)", "aps", original, modify(original, 500, 20));
}

TEST_CASE("Native APS N64 builder RLE round-trip") {
  Bytes original = make_original(1024);
  original[0] = 0x80;
  original[0x3C] = 0x4E;
  original[0x3D] = 0x36;
  original[0x3E] = 0x45;
  Bytes modified = original;
  std::fill(modified.begin() + 500, modified.begin() + 530, 0x99);
  round_trip("APS (N64)", "aps", original, modified);
}

TEST_CASE("Native xdelta builder round-trip when available") {
  ToolResolver resolver;
  const std::string binary = resolver.resolve("xdelta3");
  if (binary.empty() || !testutil::fs::is_regular_file(from_utf8(binary))) {
    WARN("xdelta3 is not available; skipping xdelta builder test");
    return;
  }
  const Bytes original = make_original(2000);
  round_trip("xdelta", "xdelta", original, modify(original, 500, 20), &resolver);
}

TEST_CASE("Native patch builder C ABI and manifest") {
  testutil::TempDir tmp("patch_builder_c_api");
  const auto original_path = tmp.path / "original.bin";
  const auto modified_path = tmp.path / "modified.bin";
  const auto patch_path = tmp.path / "patch.ips";
  const auto output_path = tmp.path / "output.bin";
  const Bytes original = make_original(512);
  const Bytes modified = modify(original, 100, 10);
  testutil::write_bytes(original_path, original);
  testutil::write_bytes(modified_path, modified);

  int progress_calls = 0;
  OpenRomPatchBuildResult built{};
  REQUIRE(openrom_build_patch(original_path.string().c_str(),
                              modified_path.string().c_str(),
                              patch_path.string().c_str(), "IPS", "test", 0,
                              &built, progress_callback, &progress_calls));
  CHECK(built.success == 1);
  CHECK(std::string(built.format) == "IPS");
  CHECK(built.output_size > 0);
  CHECK(std::string(built.manifest_path) == patch_path.string() + ".json");
  CHECK(progress_calls >= 2);

  OpenRomPatchResult applied{};
  REQUIRE(openrom_patch(patch_path.string().c_str(),
                        original_path.string().c_str(),
                        output_path.string().c_str(), 0, &applied));
  CHECK(applied.success == 1);
  CHECK(testutil::read_bytes(output_path) == modified);

  testutil::write_bytes(original_path, make_original(513));
  OpenRomPatchResult mismatch{};
  CHECK_FALSE(openrom_patch(patch_path.string().c_str(),
                            original_path.string().c_str(),
                            output_path.string().c_str(), 0, &mismatch));
  CHECK(std::string(mismatch.error).find("Base ROM mismatch") !=
        std::string::npos);
}

TEST_CASE("Patch format aliases are normalized") {
  CHECK(normalize_patch_build_format("ppf3") == "ppf");
  CHECK(normalize_patch_build_format("APS (GBA)") == "aps-gba");
  CHECK(normalize_patch_build_format("aps_n64") == "aps-n64");
  CHECK(normalize_patch_build_format("aps") == "aps-n64");
  CHECK(normalize_patch_build_format("xdelta3") == "xdelta");
  CHECK(normalize_patch_build_format("unknown").empty());
  CHECK(patch_build_format_name("APS (GBA)") == "APS (GBA)");
}
