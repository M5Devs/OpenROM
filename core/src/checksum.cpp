#include "checksum.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "common.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

uint16_t read_le16(const std::vector<uint8_t>& rom, size_t off) {
  return static_cast<uint16_t>(rom[off] | (rom[off + 1] << 8));
}

void write_le16(std::vector<uint8_t>& rom, size_t off, uint16_t value) {
  rom[off] = static_cast<uint8_t>(value & 0xFF);
  rom[off + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
}

void write_be16(std::vector<uint8_t>& rom, size_t off, uint16_t value) {
  rom[off] = static_cast<uint8_t>((value >> 8) & 0xFF);
  rom[off + 1] = static_cast<uint8_t>(value & 0xFF);
}

uint32_t read_be32(const std::vector<uint8_t>& rom, size_t off) {
  return (static_cast<uint32_t>(rom[off]) << 24) |
         (static_cast<uint32_t>(rom[off + 1]) << 16) |
         (static_cast<uint32_t>(rom[off + 2]) << 8) |
         static_cast<uint32_t>(rom[off + 3]);
}

void write_be32(std::vector<uint8_t>& rom, size_t off, uint32_t value) {
  rom[off] = static_cast<uint8_t>((value >> 24) & 0xFF);
  rom[off + 1] = static_cast<uint8_t>((value >> 16) & 0xFF);
  rom[off + 2] = static_cast<uint8_t>((value >> 8) & 0xFF);
  rom[off + 3] = static_cast<uint8_t>(value & 0xFF);
}

bool matches(const std::vector<uint8_t>& rom, size_t off,
             std::initializer_list<uint8_t> bytes) {
  if (off + bytes.size() > rom.size()) return false;
  size_t i = 0;
  for (uint8_t b : bytes) {
    if (rom[off + i++] != b) return false;
  }
  return true;
}

bool contains_ascii(const std::vector<uint8_t>& rom, size_t off,
                    const char* text) {
  const size_t len = std::strlen(text);
  if (off + len > rom.size()) return false;
  for (size_t i = 0; i < len; ++i) {
    if (rom[off + i] != static_cast<uint8_t>(text[i])) return false;
  }
  return true;
}

// ── CRC32 (standard, zlib polynomial) used for N64 CIC detection ──────────────
uint32_t crc32_std(const uint8_t* data, size_t len) {
  static std::array<uint32_t, 256> table = [] {
    std::array<uint32_t, 256> t{};
    for (uint32_t i = 0; i < 256; ++i) {
      uint32_t c = i;
      for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
      t[i] = c;
    }
    return t;
  }();
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < len; ++i) crc = (crc >> 8) ^ table[(crc ^ data[i]) & 0xFF];
  return crc ^ 0xFFFFFFFFu;
}

// ── SNES ──────────────────────────────────────────────────────────────────────
bool snes_header_plausible(const std::vector<uint8_t>& rom, size_t off) {
  if (off + 0x20 > rom.size()) return false;
  const uint16_t comp = read_le16(rom, off + 0x1C);
  const uint16_t chk = read_le16(rom, off + 0x1E);
  if (static_cast<uint16_t>(comp + chk) == 0xFFFF) return true;
  int printable = 0;
  for (int i = 0; i < 21; ++i) {
    const uint8_t c = rom[off + i];
    if (c == 0x20 || (c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5A) ||
        (c >= 0x61 && c <= 0x7A))
      ++printable;
  }
  return printable >= 15;
}

bool fix_snes(std::vector<uint8_t>& rom, const std::string& hint) {
  // A 512-byte copier header (size % 1024 == 512) shifts all internal offsets.
  const size_t base = (rom.size() % 1024 == 512) ? 512 : 0;
  if (rom.size() < base + 0x8000) return false;
  const bool lo = snes_header_plausible(rom, base + 0x7FC0);
  const bool hi = snes_header_plausible(rom, base + 0xFFC0);
  size_t off;
  if (hint == "hirom") {
    off = base + 0xFFC0;
  } else if (hint == "lorom") {
    off = base + 0x7FC0;
  } else if (hi && !lo) {
    off = base + 0xFFC0;
  } else {
    off = base + 0x7FC0;
  }
  if (off + 0x20 > rom.size()) return false;
  uint16_t sum = 0;
  for (size_t i = base; i < rom.size(); ++i) {
    if (i == off + 0x1C || i == off + 0x1D || i == off + 0x1E ||
        i == off + 0x1F)
      continue;
    sum = static_cast<uint16_t>(sum + rom[i]);
  }
  // The stored checksum is chosen so the byte-sum of the whole ROM equals it.
  // For a 16-bit pair (checksum, ~checksum) the byte-sums always total 510,
  // so checksum = Σ(other bytes) + 0x1FE.
  const uint16_t checksum = static_cast<uint16_t>(sum + 0x1FE);
  const uint16_t complement = static_cast<uint16_t>(checksum ^ 0xFFFF);
  write_le16(rom, off + 0x1E, checksum);
  write_le16(rom, off + 0x1C, complement);
  return true;
}

// ── Game Boy / GBC ────────────────────────────────────────────────────────────
bool fix_gb(std::vector<uint8_t>& rom) {
  if (rom.size() < 0x150) return false;
  uint8_t x = 0;
  for (size_t i = 0x134; i <= 0x14C; ++i) x = static_cast<uint8_t>(x - rom[i] - 1);
  rom[0x14D] = x;
  uint16_t sum = 0;
  for (size_t i = 0; i < rom.size(); ++i) {
    if (i == 0x14E || i == 0x14F) continue;
    sum = static_cast<uint16_t>(sum + rom[i]);
  }
  rom[0x14E] = static_cast<uint8_t>((sum >> 8) & 0xFF);
  rom[0x14F] = static_cast<uint8_t>(sum & 0xFF);
  return true;
}

// ── Mega Drive / Genesis ──────────────────────────────────────────────────────
bool fix_md(std::vector<uint8_t>& rom) {
  if (rom.size() < 0x200) return false;
  uint16_t sum = 0;
  for (size_t i = 0x200; i + 1 < rom.size(); i += 2) {
    sum = static_cast<uint16_t>(sum + ((rom[i] << 8) | rom[i + 1]));
  }
  write_be16(rom, 0x18E, sum);
  return true;
}

// ── Game Boy Advance ──────────────────────────────────────────────────────────
bool fix_gba(std::vector<uint8_t>& rom) {
  if (rom.size() < 0xC0) return false;
  uint8_t sum = 0;
  for (size_t i = 0xA0; i <= 0xBC; ++i) sum = static_cast<uint8_t>(sum - rom[i]);
  sum = static_cast<uint8_t>(sum - 0x19);
  rom[0xBD] = sum;
  return true;
}

// ── Sega Master System / Game Gear ────────────────────────────────────────────
bool fix_sms(std::vector<uint8_t>& rom, size_t header_off) {
  if (header_off + 0x10 > rom.size()) return false;
  uint16_t sum = 0;
  for (size_t i = 0; i < header_off; ++i) sum = static_cast<uint16_t>(sum + rom[i]);
  write_le16(rom, header_off + 0x0A, sum);
  return true;
}

// ── Nintendo 64 ───────────────────────────────────────────────────────────────
uint32_t rol32(uint32_t v, uint32_t bits) {
  bits &= 0x1F;
  if (bits == 0) return v;
  return (v << bits) | (v >> (32 - bits));
}

bool fix_n64(std::vector<uint8_t>& rom) {
  constexpr size_t kHeader = 0x40;
  constexpr size_t kBcSize = 0x1000 - kHeader;
  constexpr size_t kStart = 0x1000;
  constexpr size_t kLength = 0x100000;
  if (rom.size() < kStart + kLength) return false;

  const uint32_t bc_crc = crc32_std(rom.data() + kHeader, kBcSize);
  int cic;
  uint32_t seed;
  switch (bc_crc) {
    case 0x6170A4A1: cic = 6101; seed = 0xF8CA4DDC; break;
    case 0x90BB6CB5: cic = 6102; seed = 0xF8CA4DDC; break;
    case 0x0B050EE0: cic = 6103; seed = 0xA3886759; break;
    case 0x98BC2C86: cic = 6105; seed = 0xDF26F436; break;
    case 0xACC8580A: cic = 6106; seed = 0x1FEA617A; break;
    default: return false;  // unknown CIC; leave untouched
  }

  uint32_t t1 = seed, t2 = seed, t3 = seed, t4 = seed, t5 = seed, t6 = seed;
  for (size_t i = kStart; i < kStart + kLength; i += 4) {
    const uint32_t d = read_be32(rom, i);
    if (t6 + d < t6) ++t4;
    t6 += d;
    t3 ^= d;
    const uint32_t r = rol32(d, d & 0x1F);
    t5 += r;
    if (t2 > d) t2 ^= r;
    else t2 ^= t6 ^ d;
    if (cic == 6105)
      t1 += read_be32(rom, kHeader + 0x0710 + (i & 0xFF)) ^ d;
    else
      t1 += t5 ^ d;
  }
  uint32_t crc1, crc2;
  if (cic == 6103) {
    crc1 = (t6 ^ t4) + t3;
    crc2 = (t5 ^ t2) + t1;
  } else if (cic == 6106) {
    crc1 = (t6 * t4) + t3;
    crc2 = (t5 * t2) + t1;
  } else {
    crc1 = t6 ^ t4 ^ t3;
    crc2 = t5 ^ t2 ^ t1;
  }
  write_be32(rom, 0x10, crc1);
  write_be32(rom, 0x14, crc2);
  return true;
}

std::string detect_system(const std::vector<uint8_t>& rom,
                          const std::string& ext) {
  const std::string e = lower_ascii(ext);
  // N64: big-endian magic 80 37 12 40 (also accept byte-swapped variants).
  if (matches(rom, 0, {0x80, 0x37, 0x12, 0x40}) ||
      matches(rom, 0, {0x37, 0x80, 0x40, 0x12}) ||
      matches(rom, 0, {0x40, 0x12, 0x37, 0x80})) {
    return "N64";
  }
  // GBA: fixed 0x96 marker at 0xB2 and >= 0xC0 bytes.
  if (rom.size() >= 0xC0 && rom[0xB2] == 0x96) return "GBA";
  // Game Boy: Nintendo logo at 0x104.
  if (rom.size() >= 0x150 && matches(rom, 0x104,
                                     {0xCE, 0xED, 0x66, 0x66, 0xCC, 0x0D})) {
    return "GB";
  }
  // Mega Drive / Genesis: "SEGA" at 0x100.
  if (contains_ascii(rom, 0x100, "SEGA")) return "MD";
  // Master System / Game Gear: "TMR SEGA" header.
  if (contains_ascii(rom, 0x7FF0, "TMR SEGA")) return "SMS";
  if (contains_ascii(rom, 0x3FF0, "TMR SEGA")) return "GG";
  // SNES: plausible header at LoROM/HiROM offsets.
  if (rom.size() >= 0x8000 &&
      (snes_header_plausible(rom, 0x7FC0) || snes_header_plausible(rom, 0xFFC0))) {
    return "SNES";
  }
  // Extension fallbacks.
  if (e == "nes") return "";  // iNES headers have no internal checksum
  if (e == "gba") return "GBA";
  if (e == "gb" || e == "gbc") return "GB";
  if (e == "md" || e == "gen" || e == "smd") return "MD";
  if (e == "sms") return "SMS";
  if (e == "gg") return "GG";
  if (e == "smc" || e == "sfc" || e == "fig" || e == "swc") return "SNES";
  if (e == "z64" || e == "n64" || e == "v64") return "N64";
  return "";
}

}  // namespace

std::string normalize_checksum_system(const std::string& hint) {
  const std::string h = lower_ascii(trim(hint));
  if (h.empty() || h == "auto") return "";
  if (h == "snes" || h == "lorom" || h == "hirom" || h == "smc" || h == "sfc")
    return "SNES";
  if (h == "gb" || h == "gbc" || h == "gameboy") return "GB";
  if (h == "md" || h == "genesis" || h == "megadrive" || h == "gen" ||
      h == "smd")
    return "MD";
  if (h == "n64" || h == "z64" || h == "v64") return "N64";
  if (h == "gba") return "GBA";
  if (h == "sms" || h == "mastersystem") return "SMS";
  if (h == "gg" || h == "gamegear") return "GG";
  return "";
}

std::string detect_checksum_system(const std::vector<uint8_t>& rom,
                                   const std::string& extension_hint) {
  return detect_system(rom, extension_hint);
}

ChecksumFixResult fix_checksum_bytes(std::vector<uint8_t>& rom,
                                     const std::string& system_hint) {
  ChecksumFixResult result;
  const std::string normalized = normalize_checksum_system(system_hint);
  std::string system = normalized;
  if (system.empty()) system = detect_system(rom, "");
  result.system = system;
  if (system.empty()) {
    result.error = "Could not detect ROM system for checksum fixing.";
    return result;
  }

  const std::string original_hint = lower_ascii(trim(system_hint));
  bool ok = false;
  if (system == "SNES") {
    ok = fix_snes(rom, original_hint == "hirom" || original_hint == "lorom"
                           ? original_hint
                           : "");
  } else if (system == "GB") {
    ok = fix_gb(rom);
  } else if (system == "MD") {
    ok = fix_md(rom);
  } else if (system == "GBA") {
    ok = fix_gba(rom);
  } else if (system == "SMS") {
    ok = fix_sms(rom, 0x7FF0);
  } else if (system == "GG") {
    ok = fix_sms(rom, 0x3FF0);
  } else if (system == "N64") {
    ok = fix_n64(rom);
  }

  if (!ok) {
    result.error = "Checksum fixing is not supported for this ROM (" + system +
                   ") or the file is too small.";
    return result;
  }
  result.fixed = true;
  result.changed = true;
  return result;
}

ChecksumFixResult fix_checksum_file(const std::string& path,
                                    const std::string& output_dir,
                                    const std::string& system_hint,
                                    bool backup) {
  ChecksumFixResult result;
  const fs::path file = from_utf8(path);
  if (!path_exists(file)) {
    result.error = "ROM file not found: " + path;
    return result;
  }

  std::vector<uint8_t> rom = read_file(file);
  if (rom.empty()) {
    result.error = "Failed to read ROM: " + path;
    return result;
  }

  std::string hint = system_hint;
  if (normalize_checksum_system(hint).empty() && !trim(hint).empty() &&
      lower_ascii(trim(hint)) != "auto") {
    // Unknown explicit hint: fall back to auto-detection but keep a note.
    hint = "";
  }
  result = fix_checksum_bytes(rom, hint);
  if (!result.error.empty()) return result;

  const fs::path target_dir =
      output_dir.empty() ? file.parent_path() : from_utf8(output_dir);
  std::error_code ec;
  fs::create_directories(target_dir, ec);
  const fs::path target = target_dir / file.filename();

  const bool in_place = fs::weakly_canonical(target) == fs::weakly_canonical(file);
  if (in_place && backup) {
    const fs::path bak = fs::path(path + ".bak");
    if (!path_exists(bak)) {
      fs::copy_file(file, bak, fs::copy_options::overwrite_existing, ec);
    }
  }

  if (!write_file(target, rom)) {
    result.fixed = false;
    result.error = "Failed to write output: " + to_utf8(target);
    return result;
  }
  return result;
}

}  // namespace openrom
