#include "catch.hpp"

#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "bzlib.h"
#include "checksum.h"
#include "common.h"
#include "hash.h"
#include "modules.h"
#include "openrom.h"
#include "patcher.h"
#include "test_util.h"

using namespace openrom;
using Bytes = std::vector<uint8_t>;
using testutil::TempDir;
namespace fs = std::filesystem;

namespace {

void put_be32(Bytes& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
  out.push_back(static_cast<uint8_t>(v & 0xFF));
}

void put_le32(Bytes& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xFF));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
}

// BSDiff / RUP VLV: one length byte followed by little-endian value bytes.
void put_vlv(Bytes& out, uint64_t value) {
  Bytes tmp;
  uint64_t v = value;
  while (v) {
    tmp.push_back(static_cast<uint8_t>(v & 0xFF));
    v >>= 8;
  }
  out.push_back(static_cast<uint8_t>(tmp.size()));
  out.insert(out.end(), tmp.begin(), tmp.end());
}

Bytes md5_raw(const Bytes& data) {
  Md5 md5;
  if (!data.empty()) md5.update(data.data(), data.size());
  const auto digest = md5.final();
  return Bytes(digest.begin(), digest.end());
}

Bytes read_file_bytes(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return Bytes((std::istreambuf_iterator<char>(in)),
               std::istreambuf_iterator<char>());
}

Bytes bz2_compress(const Bytes& data) {
  unsigned int dest_len = static_cast<unsigned int>(data.size() + data.size() / 100 + 600);
  Bytes out(dest_len);
  char empty = 0;
  const char* src = data.empty() ? &empty : reinterpret_cast<const char*>(data.data());
  int rc = BZ2_bzBuffToBuffCompress(reinterpret_cast<char*>(out.data()), &dest_len,
                                    const_cast<char*>(src),
                                    static_cast<unsigned int>(data.size()), 9, 0, 30);
  REQUIRE(rc == BZ_OK);
  out.resize(dest_len);
  return out;
}

// Builds a one-record IPS patch that overwrites `data` at `offset`.
Bytes make_ips(uint32_t offset, const Bytes& data) {
  Bytes patch = {'P', 'A', 'T', 'C', 'H'};
  patch.push_back(static_cast<uint8_t>((offset >> 16) & 0xFF));
  patch.push_back(static_cast<uint8_t>((offset >> 8) & 0xFF));
  patch.push_back(static_cast<uint8_t>(offset & 0xFF));
  patch.push_back(static_cast<uint8_t>((data.size() >> 8) & 0xFF));
  patch.push_back(static_cast<uint8_t>(data.size() & 0xFF));
  patch.insert(patch.end(), data.begin(), data.end());
  patch.insert(patch.end(), {'E', 'O', 'F'});
  return patch;
}

}  // namespace

TEST_CASE("patch chain applies patches sequentially") {
  TempDir tmp("chain");
  const Bytes rom = {0x00, 0x00, 0x00, 0x00};
  const fs::path rom_path = tmp.path / "game.bin";
  testutil::write_bytes(rom_path, rom);

  const fs::path p1 = tmp.path / "one.ips";
  const fs::path p2 = tmp.path / "two.ips";
  testutil::write_bytes(p1, make_ips(0, {0xAA}));
  testutil::write_bytes(p2, make_ips(1, {0xBB}));

  const fs::path out = tmp.path / "out.bin";
  PatchChainOptions options;
  const PatchChainResult result =
      patch_chain(to_utf8(rom_path), {to_utf8(p1), to_utf8(p2)}, to_utf8(out),
                  options);
  REQUIRE(result.success);
  REQUIRE(result.steps.size() == 2);
  const Bytes produced = read_file_bytes(to_utf8(out));
  REQUIRE(produced == Bytes{0xAA, 0xBB, 0x00, 0x00});
}

TEST_CASE("patch chain overwrite writes back to source") {
  TempDir tmp("chain_ow");
  const fs::path rom_path = tmp.path / "game.bin";
  testutil::write_bytes(rom_path, Bytes{0x01, 0x02, 0x03});
  const fs::path p1 = tmp.path / "one.ips";
  testutil::write_bytes(p1, make_ips(2, {0x09}));

  PatchChainOptions options;
  options.overwrite = true;
  const PatchChainResult result =
      patch_chain(to_utf8(rom_path), {to_utf8(p1)}, "", options);
  REQUIRE(result.success);
  REQUIRE(read_file_bytes(to_utf8(rom_path)) == Bytes{0x01, 0x02, 0x09});
}

TEST_CASE("RUP (Ninja2) XOR patch applies forward") {
  TempDir tmp("rup");
  const Bytes rom = {0x11, 0x22, 0x33, 0x44};
  Bytes target = rom;
  const Bytes mask = {0x01, 0x02, 0x03, 0x04};
  for (size_t i = 0; i < rom.size(); ++i) target[i] ^= mask[i];

  Bytes patch = {'N', 'I', 'N', 'J', 'A', '2'};
  patch.resize(0x800, 0);  // text header is irrelevant; commands start at 0x800
  patch.push_back(0x01);   // OPEN_NEW_FILE
  put_vlv(patch, 1);       // name length
  patch.push_back('a');    // file name
  patch.push_back(0);      // rom type
  put_vlv(patch, rom.size());
  put_vlv(patch, target.size());
  for (uint8_t b : md5_raw(rom)) patch.push_back(b);
  for (uint8_t b : md5_raw(target)) patch.push_back(b);
  patch.push_back(0x02);  // XOR_RECORD
  put_vlv(patch, 0);      // offset
  put_vlv(patch, mask.size());
  patch.insert(patch.end(), mask.begin(), mask.end());
  patch.push_back(0x00);  // END

  const fs::path rom_path = tmp.path / "game.bin";
  const fs::path patch_path = tmp.path / "fix.rup";
  const fs::path out = tmp.path / "out.bin";
  testutil::write_bytes(rom_path, rom);
  testutil::write_bytes(patch_path, patch);

  const PatchResult result = apply_patch(to_utf8(patch_path), to_utf8(rom_path),
                                         to_utf8(out), false);
  REQUIRE(result.success);
  REQUIRE(result.report.format == "RUP");
  REQUIRE(read_file_bytes(to_utf8(out)) == target);
}

TEST_CASE("PMSR (.mod) patch writes records") {
  TempDir tmp("pmsr");
  Bytes rom(0x400, 0);
  Bytes patch = {'P', 'M', 'S', 'R'};
  put_be32(patch, 1);        // record count
  put_be32(patch, 0x100);    // offset
  put_be32(patch, 2);        // length
  patch.push_back(0xAB);
  patch.push_back(0xCD);

  const fs::path rom_path = tmp.path / "paper.bin";
  const fs::path patch_path = tmp.path / "mod.mod";
  const fs::path out = tmp.path / "out.bin";
  testutil::write_bytes(rom_path, rom);
  testutil::write_bytes(patch_path, patch);

  const PatchResult result = apply_patch(to_utf8(patch_path), to_utf8(rom_path),
                                         to_utf8(out), true);
  REQUIRE(result.success);
  const Bytes produced = read_file_bytes(to_utf8(out));
  REQUIRE(produced.size() == 41943040u);  // Paper Mario target size
  REQUIRE(produced[0x100] == 0xAB);
  REQUIRE(produced[0x101] == 0xCD);
}

TEST_CASE("classic XDelta1 simple stream applies ADD/COPY/RUN") {
  TempDir tmp("xd1");
  const Bytes rom = {0x10, 0x20, 0x30, 0x40};
  Bytes patch = {'%', 'X', 'D', 'E', 'L', 'T', 'A', '%'};
  patch.push_back(0x00);  // version 0 (classic simple stream)
  // ADD 4 literal bytes
  patch.push_back(static_cast<uint8_t>((4 << 2) | 1));
  patch.insert(patch.end(), {0xDE, 0xAD, 0xBE, 0xEF});
  // COPY 2 bytes from source offset 0
  patch.push_back(static_cast<uint8_t>((2 << 2) | 2));
  patch.push_back(0x00);  // offset varlen 0
  // RUN 3 bytes of 0xAA
  patch.push_back(static_cast<uint8_t>((3 << 2) | 0));
  patch.push_back(0xAA);

  const fs::path rom_path = tmp.path / "game.bin";
  const fs::path patch_path = tmp.path / "fix.xdelta";
  const fs::path out = tmp.path / "out.bin";
  testutil::write_bytes(rom_path, rom);
  testutil::write_bytes(patch_path, patch);

  const PatchResult result = apply_patch(to_utf8(patch_path), to_utf8(rom_path),
                                         to_utf8(out), true);
  REQUIRE(result.success);
  REQUIRE(read_file_bytes(to_utf8(out)) ==
          Bytes{0xDE, 0xAD, 0xBE, 0xEF, 0x10, 0x20, 0xAA, 0xAA, 0xAA});
}

TEST_CASE("BSDiff (.bdf) patch applies") {
  TempDir tmp("bdf");
  Bytes rom = {0x10, 0x20, 0x30, 0x40};
  Bytes target = {0x11, 0x25, 0x2F, 0x50};

  Bytes diff;
  for (size_t i = 0; i < rom.size(); ++i)
    diff.push_back(static_cast<uint8_t>(target[i] - rom[i]));

  Bytes control;
  auto put_ctrl = [&](uint64_t v) {
    for (int i = 0; i < 8; ++i)
      control.push_back(static_cast<uint8_t>((v >> (8 * i)) & 0xFF));
  };
  put_ctrl(static_cast<uint64_t>(target.size()));  // add length
  put_ctrl(0);                                     // copy length
  put_ctrl(0);                                     // skip

  const Bytes ctrl_z = bz2_compress(control);
  const Bytes diff_z = bz2_compress(diff);
  const Bytes extra_z = bz2_compress({});

  Bytes patch = {'B', 'S', 'D', 'I', 'F', 'F', '4', '0'};
  auto put_off = [&](uint64_t v) {
    for (int i = 0; i < 8; ++i) patch.push_back(static_cast<uint8_t>((v >> (8 * i)) & 0xFF));
  };
  put_off(ctrl_z.size());
  put_off(diff_z.size());
  put_off(target.size());
  patch.insert(patch.end(), ctrl_z.begin(), ctrl_z.end());
  patch.insert(patch.end(), diff_z.begin(), diff_z.end());
  patch.insert(patch.end(), extra_z.begin(), extra_z.end());

  const fs::path rom_path = tmp.path / "game.bin";
  const fs::path patch_path = tmp.path / "fix.bdf";
  const fs::path out = tmp.path / "out.bin";
  testutil::write_bytes(rom_path, rom);
  testutil::write_bytes(patch_path, patch);

  const PatchResult result = apply_patch(to_utf8(patch_path), to_utf8(rom_path),
                                         to_utf8(out), true);
  INFO("bdf error: " << result.error);
  REQUIRE(result.success);
  REQUIRE(read_file_bytes(to_utf8(out)) == target);
}

TEST_CASE("fix_checksum rewrites Game Boy header and global checksum") {
  Bytes rom(0x200, 0);
  rom[0x134] = 'T';
  rom[0x135] = 'E';
  rom[0x136] = 'S';
  rom[0x137] = 'T';
  const ChecksumFixResult result = fix_checksum_bytes(rom, "gb");
  REQUIRE(result.fixed);
  uint8_t x = 0;
  for (size_t i = 0x134; i <= 0x14C; ++i) x = static_cast<uint8_t>(x - rom[i] - 1);
  REQUIRE(rom[0x14D] == x);
  uint16_t sum = 0;
  for (size_t i = 0; i < rom.size(); ++i) {
    if (i == 0x14E || i == 0x14F) continue;
    sum = static_cast<uint16_t>(sum + rom[i]);
  }
  REQUIRE(((rom[0x14E] << 8) | rom[0x14F]) == sum);
}

TEST_CASE("fix_checksum rewrites Mega Drive checksum") {
  Bytes rom(0x300, 0);
  rom[0x100] = 'S'; rom[0x101] = 'E'; rom[0x102] = 'G'; rom[0x103] = 'A';
  for (size_t i = 0x200; i < rom.size(); ++i) rom[i] = static_cast<uint8_t>(i);
  const ChecksumFixResult result = fix_checksum_bytes(rom, "md");
  REQUIRE(result.fixed);
  uint16_t sum = 0;
  for (size_t i = 0x200; i + 1 < rom.size(); i += 2)
    sum = static_cast<uint16_t>(sum + ((rom[i] << 8) | rom[i + 1]));
  REQUIRE(((rom[0x18E] << 8) | rom[0x18F]) == sum);
}

TEST_CASE("fix_checksum rewrites GBA header checksum") {
  Bytes rom(0x100, 0);
  rom[0xB2] = 0x96;
  for (size_t i = 0xA0; i <= 0xBC; ++i) rom[i] = static_cast<uint8_t>(i);
  const ChecksumFixResult result = fix_checksum_bytes(rom, "gba");
  REQUIRE(result.fixed);
  uint8_t sum = 0;
  for (size_t i = 0xA0; i <= 0xBC; ++i) sum = static_cast<uint8_t>(sum - rom[i]);
  sum = static_cast<uint8_t>(sum - 0x19);
  REQUIRE(rom[0xBD] == sum);
}

TEST_CASE("fix_checksum rewrites SNES LoROM checksum and complement") {
  Bytes rom(0x8000, 0);
  // Plausible LoROM header title.
  const char* title = "OPENROM TEST GAME   ";
  for (int i = 0; i < 20; ++i) rom[0x7FC0 + i] = static_cast<uint8_t>(title[i]);
  const ChecksumFixResult result = fix_checksum_bytes(rom, "snes");
  REQUIRE(result.fixed);
  const uint16_t checksum = static_cast<uint16_t>(rom[0x7FDE] | (rom[0x7FDF] << 8));
  const uint16_t complement = static_cast<uint16_t>(rom[0x7FDC] | (rom[0x7FDD] << 8));
  REQUIRE(static_cast<uint16_t>(checksum + complement) == 0xFFFF);
  uint16_t sum = 0;
  for (uint8_t b : rom) sum = static_cast<uint16_t>(sum + b);
  REQUIRE(sum == checksum);
}

TEST_CASE("fix_checksum rewrites Master System checksum") {
  Bytes rom(0x8000, 0);
  const char* magic = "TMR SEGA";
  for (int i = 0; i < 8; ++i) rom[0x7FF0 + i] = static_cast<uint8_t>(magic[i]);
  const ChecksumFixResult result = fix_checksum_bytes(rom, "sms");
  REQUIRE(result.fixed);
  uint16_t sum = 0;
  for (size_t i = 0; i < 0x7FF0; ++i) sum = static_cast<uint16_t>(sum + rom[i]);
  REQUIRE(static_cast<uint16_t>(rom[0x7FFA] | (rom[0x7FFB] << 8)) == sum);
}

TEST_CASE("fix_checksum rejects N64 ROMs it cannot detect a CIC for") {
  Bytes rom(0x200, 0);
  const ChecksumFixResult result = fix_checksum_bytes(rom, "n64");
  REQUIRE_FALSE(result.fixed);
  REQUIRE_FALSE(result.error.empty());
}

TEST_CASE("add_header prepends a copier header and remove_header restores it") {
  TempDir tmp("hdr");
  Bytes rom(0x400, 0x42);
  const fs::path rom_path = tmp.path / "game.sfc";
  testutil::write_bytes(rom_path, rom);

  const fs::path added = tmp.path / "headered";
  const std::string headered =
      add_header(to_utf8(rom_path), to_utf8(added), "smc", false);
  const Bytes with_header = read_file_bytes(headered);
  REQUIRE(with_header.size() == rom.size() + 512);
  REQUIRE(with_header.size() % 1024 == 512);

  const fs::path stripped = tmp.path / "stripped";
  const std::string clean = remove_header(headered, to_utf8(stripped), false);
  REQUIRE(read_file_bytes(clean) == rom);
}

TEST_CASE("add_header iNES writes the NES magic") {
  TempDir tmp("hdr_nes");
  testutil::write_bytes(tmp.path / "game.nes", Bytes(0x100, 0x00));
  const std::string out =
      add_header(to_utf8(tmp.path / "game.nes"), to_utf8(tmp.path / "out"),
                 "ines", false);
  const Bytes data = read_file_bytes(out);
  REQUIRE(data.size() == 0x110);
  REQUIRE(data[0] == 'N');
  REQUIRE(data[3] == 0x1A);
}

TEST_CASE("C API add_header, fix_checksum and patch_chain work") {
  TempDir tmp("capi");
  testutil::write_bytes(tmp.path / "game.sfc", Bytes(0x400, 0x01));

  char out_path[OPENROM_PATH_MAX]{};
  REQUIRE(openrom_add_header(to_utf8(tmp.path / "game.sfc").c_str(), nullptr,
                             "smc", 0, out_path, sizeof(out_path)) == 1);
  REQUIRE(std::string(out_path).size() > 0);

  // GB checksum via C API.
  Bytes gb(0x200, 0);
  gb[0x134] = 'A';
  const fs::path gb_path = tmp.path / "game.gb";
  testutil::write_bytes(gb_path, gb);
  OpenRomChecksumResult checksum{};
  REQUIRE(openrom_fix_checksum(to_utf8(gb_path).c_str(), nullptr, "gb", 0,
                               &checksum) == 1);
  REQUIRE(checksum.fixed == 1);
  REQUIRE(std::string(checksum.system) == "GB");

  // Patch chain via C API.
  testutil::write_bytes(tmp.path / "chain.bin", Bytes{0, 0});
  testutil::write_bytes(tmp.path / "a.ips", make_ips(0, {0x55}));
  testutil::write_bytes(tmp.path / "b.ips", make_ips(1, {0x66}));
  const std::string pa = to_utf8(tmp.path / "a.ips");
  const std::string pb = to_utf8(tmp.path / "b.ips");
  const char* patches[] = {pa.c_str(), pb.c_str()};
  OpenRomPatchChainResult chain{};
  REQUIRE(openrom_patch_chain(to_utf8(tmp.path / "chain.bin").c_str(), patches, 2,
                              to_utf8(tmp.path / "chain.out").c_str(), nullptr,
                              &chain) == 1);
  REQUIRE(read_file_bytes(to_utf8(tmp.path / "chain.out")) == Bytes{0x55, 0x66});
}
