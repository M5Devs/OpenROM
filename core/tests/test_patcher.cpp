#include "catch.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "hash.h"
#include "patcher.h"
#include "test_util.h"

using namespace openrom;
using Bytes = std::vector<uint8_t>;

namespace {

uint32_t crc32_bytes(const Bytes& data, size_t length) {
  Crc32 crc;
  if (length > 0) crc.update(data.data(), std::min(length, data.size()));
  return crc.final();
}

uint16_t crc16_bytes(const Bytes& data) {
  uint16_t crc = 0xFFFF;
  for (uint8_t byte : data) {
    crc ^= static_cast<uint16_t>(byte) << 8;
    for (int i = 0; i < 8; ++i) {
      crc = (crc & 0x8000) ? static_cast<uint16_t>((crc << 1) ^ 0x1021)
                           : static_cast<uint16_t>(crc << 1);
    }
  }
  return crc;
}

void put_le16(Bytes& out, uint16_t value) {
  out.push_back(static_cast<uint8_t>(value & 0xFF));
  out.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
}

void put_le32(Bytes& out, uint32_t value) {
  for (int i = 0; i < 4; ++i) {
    out.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
  }
}

void put_le64(Bytes& out, uint64_t value) {
  for (int i = 0; i < 8; ++i) {
    out.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
  }
}

void put_varint(Bytes& out, uint32_t value) {
  while (true) {
    uint8_t byte = static_cast<uint8_t>(value & 0x7F);
    value >>= 7;
    if (value == 0) {
      out.push_back(static_cast<uint8_t>(byte | 0x80));
      break;
    }
    out.push_back(byte);
    --value;
  }
}

Bytes build_ips(const Bytes& original, const Bytes& modified, bool ips32) {
  Bytes patch;
  if (ips32) {
    patch.insert(patch.end(), {'I', 'P', 'S', '3', '2'});
  } else {
    patch.insert(patch.end(), {'P', 'A', 'T', 'C', 'H'});
  }
  size_t index = 0;
  while (index < std::min(original.size(), modified.size())) {
    if (original[index] == modified[index]) {
      ++index;
      continue;
    }
    const size_t start = index;
    while (index < std::min(original.size(), modified.size()) &&
           original[index] != modified[index]) {
      ++index;
    }
    const size_t length = index - start;
    if (ips32) {
      for (int shift = 24; shift >= 0; shift -= 8) {
        patch.push_back(static_cast<uint8_t>((start >> shift) & 0xFF));
      }
    } else {
      for (int shift = 16; shift >= 0; shift -= 8) {
        patch.push_back(static_cast<uint8_t>((start >> shift) & 0xFF));
      }
    }
    patch.push_back(static_cast<uint8_t>((length >> 8) & 0xFF));
    patch.push_back(static_cast<uint8_t>(length & 0xFF));
    patch.insert(patch.end(), modified.begin() + static_cast<std::ptrdiff_t>(start),
                 modified.begin() + static_cast<std::ptrdiff_t>(start + length));
  }
  if (ips32) {
    patch.insert(patch.end(), {'E', 'E', 'O', 'F'});
  } else {
    patch.insert(patch.end(), {'E', 'O', 'F'});
  }
  return patch;
}

Bytes build_ups(const Bytes& original, const Bytes& modified) {
  Bytes patch = {'U', 'P', 'S', '1'};
  put_varint(patch, static_cast<uint32_t>(original.size()));
  put_varint(patch, static_cast<uint32_t>(modified.size()));
  size_t index = 0;
  uint32_t current_offset = 0;
  while (index < std::min(original.size(), modified.size())) {
    if (original[index] == modified[index]) {
      ++index;
      continue;
    }
    const size_t start = index;
    while (index < std::min(original.size(), modified.size()) &&
           original[index] != modified[index]) {
      ++index;
    }
    put_varint(patch, static_cast<uint32_t>(start) - current_offset);
    current_offset = static_cast<uint32_t>(start);
    for (size_t i = start; i < index; ++i) {
      patch.push_back(static_cast<uint8_t>(original[i] ^ modified[i]));
    }
    patch.push_back(0);
  }
  put_le32(patch, crc32_bytes(original, original.size()));
  put_le32(patch, crc32_bytes(modified, modified.size()));
  put_le32(patch, crc32_bytes(patch, patch.size()));
  return patch;
}

Bytes build_bps(const Bytes& original, const Bytes& modified) {
  Bytes patch = {'B', 'P', 'S', '1'};
  put_varint(patch, static_cast<uint32_t>(original.size()));
  put_varint(patch, static_cast<uint32_t>(modified.size()));
  put_varint(patch, 0);
  const uint32_t length_field =
      static_cast<uint32_t>(((modified.size() - 1) << 2) | 1);
  put_varint(patch, length_field);
  patch.insert(patch.end(), modified.begin(), modified.end());
  put_le32(patch, crc32_bytes(original, original.size()));
  put_le32(patch, crc32_bytes(modified, modified.size()));
  put_le32(patch, crc32_bytes(patch, patch.size()));
  return patch;
}

Bytes build_ppf3(uint64_t offset, const Bytes& data) {
  Bytes patch(60, 0);
  patch[0] = 'P';
  patch[1] = 'P';
  patch[2] = 'F';
  patch[3] = '3';
  patch[4] = '0';
  patch[56] = 0;  // image type
  patch[57] = 0;  // no block check
  patch[58] = 0;  // no undo data
  put_le64(patch, offset);
  patch.push_back(static_cast<uint8_t>(data.size()));
  patch.insert(patch.end(), data.begin(), data.end());
  return patch;
}

Bytes build_aps_gba(const Bytes& original, const Bytes& modified) {
  Bytes patch = {'A', 'P', 'S', '1'};
  put_le32(patch, static_cast<uint32_t>(original.size()));
  put_le32(patch, static_cast<uint32_t>(modified.size()));
  constexpr size_t kChunk = 65536;
  Bytes original_chunk(kChunk, 0);
  Bytes modified_chunk(kChunk, 0);
  std::memcpy(original_chunk.data(), original.data(),
              std::min(original.size(), kChunk));
  std::memcpy(modified_chunk.data(), modified.data(),
              std::min(modified.size(), kChunk));
  put_le32(patch, 0);
  put_le16(patch, crc16_bytes(original_chunk));
  put_le16(patch, crc16_bytes(modified_chunk));
  for (size_t i = 0; i < kChunk; ++i) {
    patch.push_back(static_cast<uint8_t>(original_chunk[i] ^ modified_chunk[i]));
  }
  return patch;
}

Bytes build_aps_n64(const Bytes& original, const Bytes& modified, bool with_header) {
  Bytes patch = {'A', 'P', 'S', '1', '0'};
  patch.push_back(with_header ? 1 : 0);
  patch.push_back(0);
  patch.insert(patch.end(), 50, 0);
  if (with_header) {
    patch.push_back(1);  // big endian
    patch.push_back(original[0x3C]);
    patch.push_back(original[0x3D]);
    patch.push_back(original[0x3E]);
    patch.insert(patch.end(), original.begin() + 0x10, original.begin() + 0x18);
    patch.insert(patch.end(), 5, 0);
  }
  put_le32(patch, static_cast<uint32_t>(modified.size()));
  const size_t start = 500;
  put_le32(patch, static_cast<uint32_t>(start));
  patch.push_back(20);
  patch.insert(patch.end(), modified.begin() + static_cast<std::ptrdiff_t>(start),
               modified.begin() + static_cast<std::ptrdiff_t>(start + 20));
  return patch;
}

Bytes build_dps(const Bytes& original, const Bytes& modified) {
  Bytes patch(198, 0);
  patch[193] = 1;
  const uint32_t size = static_cast<uint32_t>(original.size());
  patch[194] = static_cast<uint8_t>(size & 0xFF);
  patch[195] = static_cast<uint8_t>((size >> 8) & 0xFF);
  patch[196] = static_cast<uint8_t>((size >> 16) & 0xFF);
  patch[197] = static_cast<uint8_t>((size >> 24) & 0xFF);
  patch.push_back(0);
  put_le32(patch, 0);
  put_le32(patch, 0);
  put_le32(patch, static_cast<uint32_t>(original.size()));
  patch.push_back(1);
  put_le32(patch, 200);
  put_le32(patch, 8);
  patch.insert(patch.end(), modified.begin() + 200, modified.begin() + 208);
  return patch;
}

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
    modified[offset + i] = static_cast<uint8_t>(modified[offset + i] ^ 0x5A);
  }
  return modified;
}

void expect_patch(const Bytes& patch, const Bytes& original, const Bytes& expected,
                  const std::string& extension, const std::string& format) {
  testutil::TempDir tmp("patcher_" + extension);
  const auto patch_path = tmp.path / ("patch." + extension);
  const auto rom_path = tmp.path / "rom.bin";
  const auto out_path = tmp.path / "out.bin";
  testutil::write_bytes(patch_path, patch);
  testutil::write_bytes(rom_path, original);
  const PatchResult result = apply_patch(patch_path.string(), rom_path.string(),
                                         out_path.string());
  INFO(result.error);
  REQUIRE(result.success);
  CHECK(result.report.format == format);
  CHECK(testutil::read_bytes(out_path) == expected);
}

}  // namespace

TEST_CASE("IPS round-trip") {
  const Bytes original = make_original(1000);
  const Bytes modified = modify(original, 100, 10);
  expect_patch(build_ips(original, modified, false), original, modified, "ips", "IPS");
}

TEST_CASE("IPS32 round-trip") {
  const Bytes original = make_original(1500);
  const Bytes modified = modify(original, 300, 15);
  expect_patch(build_ips(original, modified, true), original, modified, "ips32", "IPS32");
}

TEST_CASE("EBP is applied as IPS") {
  const Bytes original = make_original(800);
  const Bytes modified = modify(original, 200, 8);
  expect_patch(build_ips(original, modified, false), original, modified, "ebp", "EBP");
}

TEST_CASE("UPS forward and reverse round-trip") {
  const Bytes original = make_original(3000);
  const Bytes modified = modify(original, 1200, 25);
  const Bytes patch = build_ups(original, modified);
  expect_patch(patch, original, modified, "ups", "UPS");
  expect_patch(patch, modified, original, "ups", "UPS");
}

TEST_CASE("BPS round-trip") {
  const Bytes original = make_original(2000);
  const Bytes modified = modify(original, 500, 20);
  expect_patch(build_bps(original, modified), original, modified, "bps", "BPS");
}

TEST_CASE("PPF3 round-trip") {
  const Bytes original = make_original(2000);
  const Bytes modified = modify(original, 200, 15);
  const Bytes patch = build_ppf3(200, Bytes(modified.begin() + 200, modified.begin() + 215));
  expect_patch(patch, original, modified, "ppf", "PPF");
}

TEST_CASE("APS GBA round-trip") {
  const Bytes original = make_original(70000);
  const Bytes modified = modify(original, 1000, 30);
  expect_patch(build_aps_gba(original, modified), original, modified, "aps", "APS");
}

TEST_CASE("APS N64 simple round-trip") {
  const Bytes original = make_original(1024);
  const Bytes modified = modify(original, 500, 20);
  expect_patch(build_aps_n64(original, modified, false), original, modified, "aps", "APS");
}

TEST_CASE("APS N64 header validation round-trip") {
  Bytes original = make_original(1024);
  original[0] = 0x80;
  original[0x3C] = 0x4E;
  original[0x3D] = 0x36;
  original[0x3E] = 0x45;
  for (int i = 0; i < 8; ++i) original[0x10 + i] = static_cast<uint8_t>(i + 1);
  const Bytes modified = modify(original, 500, 20);
  expect_patch(build_aps_n64(original, modified, true), original, modified, "aps", "APS");
}

TEST_CASE("DPS round-trip") {
  const Bytes original = make_original(1024);
  const Bytes modified = modify(original, 200, 8);
  expect_patch(build_dps(original, modified), original, modified, "dps", "DPS");
}

TEST_CASE("Patch factory recognizes all supported extensions") {
  CHECK(is_supported_patch("game.ips"));
  CHECK(is_supported_patch("game.IPS32"));
  CHECK(is_supported_patch("game.bps"));
  CHECK(is_supported_patch("game.xdelta"));
  CHECK(is_supported_patch("game.ssp"));
  CHECK_FALSE(is_supported_patch("game.iso"));
  CHECK(patch_format_for_path("patch.bps") == "BPS");
  CHECK(patch_format_for_path("patch.ips") == "IPS");
  CHECK(patch_format_for_path("patch.vcdiff") == "xdelta");
  CHECK(patch_format_for_path("game.ssp") == "SSP (Saturn)");
  CHECK(patch_format_for_path("patch.unknown").empty());
}
