#include "patcher.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>

#include "common.h"
#include "bz2_decompress.h"
#include "checksum.h"
#include "hash.h"
#include "modules.h"
#include "patch_archive.h"
#include "patch_builder.h"
#include "process.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;

Bytes read_all(const std::string& path) {
  std::ifstream in(from_utf8(path), std::ios::binary);
  if (!in) throw std::runtime_error("File not found: " + path);
  in.seekg(0, std::ios::end);
  const auto size = in.tellg();
  in.seekg(0, std::ios::beg);
  Bytes data(static_cast<size_t>(size));
  in.read(reinterpret_cast<char*>(data.data()),
          static_cast<std::streamsize>(data.size()));
  return data;
}

void write_all(const std::string& path, const Bytes& data) {
  std::ofstream out(from_utf8(path), std::ios::binary | std::ios::trunc);
  if (!out) throw std::runtime_error("Cannot write output: " + path);
  out.write(reinterpret_cast<const char*>(data.data()),
            static_cast<std::streamsize>(data.size()));
}

uint16_t le16(const Bytes& data, size_t offset) {
  if (offset + 2 > data.size()) throw std::runtime_error("Truncated patch.");
  return static_cast<uint16_t>(data[offset]) |
         static_cast<uint16_t>(data[offset + 1] << 8);
}

uint32_t le32(const Bytes& data, size_t offset) {
  if (offset + 4 > data.size()) throw std::runtime_error("Truncated patch.");
  return static_cast<uint32_t>(data[offset]) |
         (static_cast<uint32_t>(data[offset + 1]) << 8) |
         (static_cast<uint32_t>(data[offset + 2]) << 16) |
         (static_cast<uint32_t>(data[offset + 3]) << 24);
}

uint64_t le64(const Bytes& data, size_t offset) {
  if (offset + 8 > data.size()) throw std::runtime_error("Truncated patch.");
  uint64_t value = 0;
  for (int i = 0; i < 8; ++i) {
    value |= static_cast<uint64_t>(data[offset + static_cast<size_t>(i)])
             << (8 * i);
  }
  return value;
}

uint32_t crc32_bytes(const Bytes& data, size_t length) {
  Crc32 crc;
  if (length > 0) crc.update(data.data(), std::min(length, data.size()));
  return crc.final();
}

uint16_t crc16_ccitt(const Bytes& data) {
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

uint32_t decode_varint(const Bytes& data, size_t& pos) {
  uint32_t value = 0;
  uint32_t shift = 1;
  while (true) {
    if (pos >= data.size()) throw std::runtime_error("Truncated patch.");
    const uint8_t byte = data[pos++];
    value += static_cast<uint32_t>(byte & 0x7F) * shift;
    if ((byte & 0x80) != 0) break;
    shift <<= 7;
    value += shift;
  }
  return value;
}

int64_t decode_signed(uint32_t value) {
  const int64_t magnitude = static_cast<int64_t>(value >> 1);
  return (value & 1) ? -magnitude : magnitude;
}

Bytes read_at(const Bytes& source, size_t offset, size_t length) {
  Bytes out(length, 0);
  if (offset < source.size()) {
    const size_t available = std::min(length, source.size() - offset);
    std::memcpy(out.data(), source.data() + offset, available);
  }
  return out;
}

void write_at(Bytes& target, size_t offset, const uint8_t* data, size_t length) {
  if (target.size() < offset + length) target.resize(offset + length, 0);
  std::memcpy(target.data() + offset, data, length);
}

void write_at(Bytes& target, size_t offset, const Bytes& data) {
  write_at(target, offset, data.data(), data.size());
}

void append_available(Bytes& target, const Bytes& source, size_t offset,
                      size_t length) {
  if (offset >= source.size()) return;
  const size_t available = std::min(length, source.size() - offset);
  target.insert(target.end(), source.begin() + static_cast<std::ptrdiff_t>(offset),
                source.begin() + static_cast<std::ptrdiff_t>(offset + available));
}

PatchCheck check(const std::string& label, bool skipped) {
  return PatchCheck{label, skipped};
}

PatchReport apply_ips(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      const std::string& format, Bytes& output) {
  (void)ignore_checksum;
  if (patch.size() < 8) throw std::runtime_error("Patch file is too small or corrupted.");
  const bool ips32 = patch.size() >= 5 && patch[0] == 'I' && patch[1] == 'P' &&
                     patch[2] == 'S' && patch[3] == '3' && patch[4] == '2';
  if (ips32 && patch.size() < 9) {
    throw std::runtime_error("Patch file is too small or corrupted.");
  }
  const bool ips = patch.size() >= 5 && patch[0] == 'P' && patch[1] == 'A' &&
                   patch[2] == 'T' && patch[3] == 'C' && patch[4] == 'H';
  if (!ips && !ips32) throw std::runtime_error("Not a valid IPS patch.");

  const size_t offset_bytes = ips32 ? 4 : 3;
  const uint32_t eof_magic = ips32 ? 0x45454F46u : 0x454F46u;
  size_t pos = 5;
  Bytes out;
  size_t rom_pos = 0;
  size_t out_pos = 0;

  auto read_offset = [&]() -> std::optional<uint32_t> {
    if (pos + offset_bytes > patch.size()) return std::nullopt;
    uint32_t value = 0;
    for (size_t i = 0; i < offset_bytes; ++i) value = (value << 8) | patch[pos++];
    return value;
  };

  while (true) {
    const auto offset_opt = read_offset();
    if (!offset_opt.has_value()) break;
    const uint32_t offset = *offset_opt;
    if (offset == eof_magic) {
      if (rom_pos < rom.size()) {
        size_t tail_size = rom.size() - rom_pos;
        if (pos + offset_bytes <= patch.size()) {
          const auto truncate_opt = read_offset();
          if (truncate_opt.has_value() && *truncate_opt >= rom_pos) {
            tail_size = *truncate_opt - rom_pos;
          }
        }
        append_available(out, rom, rom_pos, tail_size);
      }
      break;
    }

    if (offset <= rom.size()) {
      if (out_pos < offset) {
        const size_t size = offset - out_pos;
        append_available(out, rom, rom_pos, size);
        rom_pos += size;
        out_pos += size;
      }
    } else {
      if (out_pos < rom.size()) {
        const size_t size = rom.size() - out_pos;
        append_available(out, rom, rom_pos, size);
        rom_pos += size;
        out_pos += size;
      }
      if (out_pos < offset) {
        out.insert(out.end(), offset - out_pos, 0);
        out_pos = offset;
      }
    }

    if (pos + 2 > patch.size()) break;
    const uint16_t size = static_cast<uint16_t>((patch[pos] << 8) | patch[pos + 1]);
    pos += 2;
    if (size == 0) {
      if (pos + 2 > patch.size()) break;
      const uint16_t rle_size =
          static_cast<uint16_t>((patch[pos] << 8) | patch[pos + 1]);
      pos += 2;
      if (pos >= patch.size()) break;
      const uint8_t value = patch[pos++];
      out.insert(out.end(), rle_size, value);
      out_pos += rle_size;
      if (offset <= rom.size()) {
        rom_pos = std::min(rom.size(), rom_pos + rle_size);
      }
    } else {
      if (pos + size > patch.size()) break;
      out.insert(out.end(), patch.begin() + static_cast<std::ptrdiff_t>(pos),
                 patch.begin() + static_cast<std::ptrdiff_t>(pos + size));
      pos += size;
      out_pos += size;
      if (offset <= rom.size()) {
        rom_pos = std::min(rom.size(), rom_pos + size);
      }
    }
  }

  output = std::move(out);
  return PatchReport{format, {}};
}

PatchReport apply_ups(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  if (patch.size() < 18) throw std::runtime_error("Patch file is too small or corrupted.");
  if (!(patch[0] == 'U' && patch[1] == 'P' && patch[2] == 'S' && patch[3] == '1')) {
    throw std::runtime_error("Not a valid UPS patch.");
  }
  const size_t length = patch.size();
  uint32_t input_crc = le32(patch, length - 12);
  uint32_t output_crc = le32(patch, length - 8);
  const uint32_t patch_crc = le32(patch, length - 4);
  if (!ignore_checksum && crc32_bytes(patch, length - 4) != patch_crc) {
    throw std::runtime_error("Patch file is corrupted (CRC mismatch).");
  }

  size_t pos = 4;
  uint32_t x_size = decode_varint(patch, pos);
  uint32_t y_size = decode_varint(patch, pos);
  const uint32_t real_crc = crc32_bytes(rom, rom.size());

  if (rom.size() == x_size && real_crc == input_crc) {
    // forward
  } else if (rom.size() == y_size && real_crc == output_crc) {
    std::swap(x_size, y_size);
    std::swap(input_crc, output_crc);
  } else if (!ignore_checksum) {
    throw std::runtime_error("ROM is not compatible with this patch.");
  }

  Bytes out(y_size, 0);
  size_t out_pos = 0;
  size_t rom_cursor = 0;
  size_t offset = 0;
  while (pos < length - 12) {
    offset += decode_varint(patch, pos);
    if (offset > y_size) continue;
    const size_t copy_len = offset - out_pos;
    if (copy_len > 0) {
      const size_t available = rom.size() - std::min(rom_cursor, rom.size());
      const size_t n = std::min(copy_len, available);
      if (n > 0) {
        std::memcpy(out.data() + out_pos, rom.data() + rom_cursor, n);
        rom_cursor += n;
      }
      out_pos = offset;
    }
    for (size_t i = offset; i < y_size; ++i) {
      if (pos >= length - 12) break;
      const uint8_t x = patch[pos++];
      ++offset;
      if (x == 0) break;
      uint8_t y = 0;
      if (i < x_size) {
        if (rom_cursor < rom.size()) y = rom[rom_cursor];
        ++rom_cursor;
      }
      if (out_pos < out.size()) out[out_pos] = static_cast<uint8_t>(x ^ y);
      ++out_pos;
    }
  }

  const size_t tail = y_size - std::min(out_pos, static_cast<size_t>(y_size));
  if (tail > 0) {
    const size_t available = rom.size() - std::min(rom_cursor, rom.size());
    const size_t n = std::min(tail, available);
    if (n > 0) std::memcpy(out.data() + out_pos, rom.data() + rom_cursor, n);
  }

  if (!ignore_checksum && crc32_bytes(out, out.size()) != output_crc) {
    throw std::runtime_error("Wrong checksum after patching.");
  }
  output = std::move(out);
  const bool skipped = ignore_checksum;
  return PatchReport{"UPS", {check("Patch (CRC32)", skipped),
                             check("Source ROM (CRC32)", skipped),
                             check("Output (CRC32)", skipped)}};
}

PatchReport apply_bps(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  if (patch.size() < 19) throw std::runtime_error("Patch file is too small or corrupted.");
  if (!(patch[0] == 'B' && patch[1] == 'P' && patch[2] == 'S' && patch[3] == '1')) {
    throw std::runtime_error("Not a valid BPS patch.");
  }
  const size_t length = patch.size();
  const uint32_t source_crc = le32(patch, length - 12);
  const uint32_t target_crc = le32(patch, length - 8);
  const uint32_t patch_crc = le32(patch, length - 4);
  if (!ignore_checksum) {
    if (crc32_bytes(patch, length - 4) != patch_crc) {
      throw std::runtime_error("Patch file is corrupted (CRC mismatch).");
    }
    if (crc32_bytes(rom, rom.size()) != source_crc) {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
  }

  size_t pos = 4;
  decode_varint(patch, pos);
  const uint32_t target_size = decode_varint(patch, pos);
  const uint32_t metadata_size = decode_varint(patch, pos);
  pos += metadata_size;

  Bytes out(target_size, 0);
  size_t output_pos = 0;
  size_t rom_rel = 0;
  size_t out_rel = 0;
  while (pos < length - 12) {
    const uint32_t length_field = decode_varint(patch, pos);
    const uint8_t mode = static_cast<uint8_t>(length_field & 3);
    const size_t copy_length = (length_field >> 2) + 1;
    switch (mode) {
      case 0: {
        const size_t source_pos = std::min(output_pos, rom.size());
        const size_t available = std::min(copy_length, rom.size() - source_pos);
        if (output_pos + available <= out.size()) {
          std::memcpy(out.data() + output_pos, rom.data() + source_pos, available);
        }
        output_pos += copy_length;
        break;
      }
      case 1:
        if (pos + copy_length <= patch.size() &&
            output_pos + copy_length <= out.size()) {
          std::memcpy(out.data() + output_pos, patch.data() + pos, copy_length);
        }
        pos += copy_length;
        output_pos += copy_length;
        break;
      case 2: {
        const int64_t offset = decode_signed(decode_varint(patch, pos));
        rom_rel = static_cast<size_t>(static_cast<int64_t>(rom_rel) + offset);
        if (output_pos + copy_length <= out.size() && rom_rel < rom.size()) {
          const size_t available = std::min(copy_length, rom.size() - rom_rel);
          std::memcpy(out.data() + output_pos, rom.data() + rom_rel, available);
        }
        rom_rel += copy_length;
        output_pos += copy_length;
        break;
      }
      case 3: {
        const int64_t offset = decode_signed(decode_varint(patch, pos));
        out_rel = static_cast<size_t>(static_cast<int64_t>(out_rel) + offset);
        for (size_t i = 0; i < copy_length && output_pos < out.size(); ++i) {
          if (out_rel >= out.size()) break;
          out[output_pos++] = out[out_rel++];
        }
        break;
      }
    }
  }

  if (!ignore_checksum && crc32_bytes(out, out.size()) != target_crc) {
    throw std::runtime_error("Wrong checksum after patching.");
  }
  output = std::move(out);
  const bool skipped = ignore_checksum;
  return PatchReport{"BPS", {check("Patch (CRC32)", skipped),
                             check("Source ROM (CRC32)", skipped),
                             check("Output (CRC32)", skipped)}};
}

size_t ppf_size_file_id(const Bytes& patch, int version) {
  const size_t trailer = version == 2 ? 4 : 2;
  if (patch.size() < 4 + trailer) return 0;
  const size_t pos = patch.size() - trailer - 4;
  if (!(patch[pos] == '.' && patch[pos + 1] == 'D' && patch[pos + 2] == 'I' &&
        patch[pos + 3] == 'Z')) {
    return 0;
  }
  const size_t result =
      version == 2 ? le32(patch, patch.size() - trailer)
                   : le16(patch, patch.size() - trailer);
  return std::min<size_t>(result, 3072);
}

PatchReport apply_ppf(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  if (patch.size() < 60) throw std::runtime_error("Patch file is too small or corrupted.");
  if (!(patch[0] == 'P' && patch[1] == 'P' && patch[2] == 'F')) {
    throw std::runtime_error("Not a valid PPF patch.");
  }
  const int version = patch[3] == '1' ? 1 : (patch[3] == '2' ? 2 : (patch[3] == '3' ? 3 : 0));
  if (version == 0) throw std::runtime_error("Not a valid PPF patch.");

  Bytes out = rom;
  std::vector<PatchCheck> checks;
  const bool skipped = ignore_checksum;
  size_t pos = 56;

  if (version == 1) {
    while (pos < patch.size()) {
      if (pos + 5 > patch.size()) break;
      const uint32_t offset = le32(patch, pos);
      pos += 4;
      const uint8_t chunk_size = patch[pos++];
      if (chunk_size == 0) break;
      if (pos + chunk_size > patch.size()) break;
      write_at(out, offset, patch.data() + pos, chunk_size);
      pos += chunk_size;
    }
  } else if (version == 2) {
    if (pos + 4 > patch.size()) throw std::runtime_error("Truncated patch.");
    const uint32_t rom_size = le32(patch, pos);
    pos += 4;
    if (!ignore_checksum && rom_size != rom.size()) {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
    if (pos + 1024 > patch.size()) throw std::runtime_error("Truncated patch.");
    const Bytes patch_block(patch.begin() + static_cast<std::ptrdiff_t>(pos),
                            patch.begin() + static_cast<std::ptrdiff_t>(pos + 1024));
    pos += 1024;
    const Bytes rom_block = read_at(out, 0x9320, 1024);
    if (!ignore_checksum && patch_block != rom_block) {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
    checks = {check("ROM size", skipped), check("ROM data block", skipped)};
    size_t data_end = patch.size();
    const size_t size_file_id = ppf_size_file_id(patch, 2);
    if (size_file_id > 0) data_end -= (18 + size_file_id + 16 + 4);
    pos = 1084;
    while (pos < data_end) {
      if (pos + 5 > patch.size()) break;
      const uint32_t offset = le32(patch, pos);
      pos += 4;
      const uint8_t chunk_size = patch[pos++];
      if (chunk_size == 0) break;
      if (pos + chunk_size > patch.size()) break;
      write_at(out, offset, patch.data() + pos, chunk_size);
      pos += chunk_size;
    }
  } else {
    if (pos + 3 > patch.size()) throw std::runtime_error("Truncated patch.");
    const uint8_t image_type = patch[pos++];
    const uint8_t block_check = patch[pos++];
    const uint8_t undo = patch[pos++];
    if (block_check == 1) {
      pos = 60;
      if (pos + 1024 > patch.size()) throw std::runtime_error("Truncated patch.");
      const Bytes patch_block(patch.begin() + static_cast<std::ptrdiff_t>(pos),
                              patch.begin() + static_cast<std::ptrdiff_t>(pos + 1024));
      pos += 1024;
      const Bytes rom_block = read_at(out, image_type == 1 ? 0x80A0 : 0x9320, 1024);
      if (!ignore_checksum && patch_block != rom_block) {
        throw std::runtime_error("ROM is not compatible with this patch.");
      }
      checks.push_back(check("ROM data block", skipped));
    }
    size_t data_end = patch.size();
    const size_t size_file_id = ppf_size_file_id(patch, 3);
    if (size_file_id > 0) data_end -= (18 + size_file_id + 16 + 2);
    pos = block_check == 1 ? 1084 : 60;
    while (pos < data_end) {
      if (pos + 9 > patch.size()) break;
      const uint64_t offset = le64(patch, pos);
      pos += 8;
      const uint8_t chunk_size = patch[pos++];
      if (chunk_size == 0) break;
      if (pos + chunk_size > patch.size()) break;
      write_at(out, static_cast<size_t>(offset), patch.data() + pos, chunk_size);
      pos += chunk_size;
      if (undo == 1) pos += chunk_size;
    }
  }

  output = std::move(out);
  return PatchReport{"PPF", checks};
}

PatchReport apply_aps_gba(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                          Bytes& output) {
  if (patch.size() < 12) throw std::runtime_error("Patch file is too small or corrupted.");
  if (!(patch[0] == 'A' && patch[1] == 'P' && patch[2] == 'S' && patch[3] == '1')) {
    throw std::runtime_error("Not a valid APS patch.");
  }
  const uint32_t file_size1 = le32(patch, 4);
  const uint32_t file_size2 = le32(patch, 8);
  constexpr size_t kChunkSize = 65536;
  Bytes out = rom;
  size_t pos = 12;
  bool is_original = false;
  bool is_modified = false;
  while (pos < patch.size()) {
    if (pos + 8 > patch.size()) break;
    const uint32_t offset = le32(patch, pos);
    pos += 4;
    const uint16_t patch_crc1 = le16(patch, pos);
    pos += 2;
    const uint16_t patch_crc2 = le16(patch, pos);
    pos += 2;
    if (pos + kChunkSize > patch.size()) throw std::runtime_error("Not a valid APS patch.");
    Bytes rom_chunk = read_at(out, offset, kChunkSize);
    const uint16_t crc = crc16_ccitt(rom_chunk);
    for (size_t i = 0; i < kChunkSize; ++i) rom_chunk[i] ^= patch[pos + i];
    pos += kChunkSize;
    if (crc == patch_crc1) {
      is_original = true;
    } else if (crc == patch_crc2) {
      is_modified = true;
    } else if (!ignore_checksum) {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
    if (is_original && is_modified) throw std::runtime_error("Not a valid APS patch.");
    write_at(out, offset, rom_chunk);
  }
  if (is_original) {
    out.resize(file_size2);
  } else if (is_modified) {
    out.resize(file_size1);
  }
  output = std::move(out);
  const bool skipped = ignore_checksum;
  return PatchReport{"APS", {check("ROM (CRC16)", skipped)}};
}

bool validate_n64_header(const Bytes& rom, uint8_t endianness, uint16_t cart_id,
                         uint8_t country, const Bytes& crc) {
  if (rom.empty()) return false;
  if ((endianness == 1 && rom[0] != 0x80) ||
      (endianness == 0 && rom[0] != 0x37)) {
    return false;
  }
  if (rom.size() < 0x40) return false;
  const uint16_t actual_id =
      endianness == 1
          ? static_cast<uint16_t>((rom[0x3C] << 8) | rom[0x3D])
          : static_cast<uint16_t>(rom[0x3C] | (rom[0x3D] << 8));
  if (actual_id != cart_id) return false;
  const uint8_t actual_country = endianness == 0 ? rom[0x3F] : rom[0x3E];
  if (actual_country != country) return false;
  if (rom.size() < 0x18) return false;
  Bytes actual_crc(rom.begin() + 0x10, rom.begin() + 0x18);
  if (endianness == 0) {
    for (size_t i = 0; i + 1 < actual_crc.size(); i += 2) {
      std::swap(actual_crc[i], actual_crc[i + 1]);
    }
  }
  return actual_crc == crc;
}

PatchReport apply_aps_n64(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                          Bytes& output) {
  if (patch.size() < 61) throw std::runtime_error("Not a valid APS patch.");
  if (!(patch[0] == 'A' && patch[1] == 'P' && patch[2] == 'S' && patch[3] == '1' &&
        patch[4] == '0')) {
    throw std::runtime_error("Not a valid APS patch.");
  }
  size_t pos = 5;
  const uint8_t patch_type = patch[pos++];
  if (patch_type != 0 && patch_type != 1) throw std::runtime_error("Not a valid APS patch.");
  const uint8_t encoding = patch[pos++];
  if (encoding != 0) throw std::runtime_error("Not a valid APS patch.");
  pos += 50;
  bool validates_header = false;
  if (patch_type == 1) {
    validates_header = true;
    if (pos + 17 > patch.size()) throw std::runtime_error("Truncated patch.");
    const uint8_t endianness = patch[pos++];
    const uint16_t cart_id = static_cast<uint16_t>((patch[pos] << 8) | patch[pos + 1]);
    pos += 2;
    const uint8_t country = patch[pos++];
    Bytes crc(patch.begin() + static_cast<std::ptrdiff_t>(pos),
              patch.begin() + static_cast<std::ptrdiff_t>(pos + 8));
    pos += 8;
    pos += 5;
    if (!ignore_checksum && !validate_n64_header(rom, endianness, cart_id, country, crc)) {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
  }
  if (pos + 4 > patch.size()) throw std::runtime_error("Truncated patch.");
  const uint32_t out_size = le32(patch, pos);
  pos += 4;

  Bytes out;
  size_t rom_pos = 0;
  size_t out_pos = 0;
  while (pos < patch.size()) {
    if (pos + 4 > patch.size()) break;
    const uint32_t offset = le32(patch, pos);
    pos += 4;
    if (offset <= rom.size()) {
      if (out_pos < offset) {
        const size_t size = offset - out_pos;
        append_available(out, rom, rom_pos, size);
        rom_pos += size;
        out_pos += size;
      }
    } else {
      if (out_pos < rom.size()) {
        const size_t size = rom.size() - out_pos;
        append_available(out, rom, rom_pos, size);
        rom_pos += size;
        out_pos += size;
      }
      if (out_pos < offset) {
        out.insert(out.end(), offset - out_pos, 0);
        out_pos = offset;
      }
    }
    if (pos >= patch.size()) break;
    const uint8_t size = patch[pos++];
    size_t advance = size;
    if (size != 0) {
      if (pos + size > patch.size()) break;
      out.insert(out.end(), patch.begin() + static_cast<std::ptrdiff_t>(pos),
                 patch.begin() + static_cast<std::ptrdiff_t>(pos + size));
      pos += size;
      out_pos += size;
    } else {
      if (pos + 2 > patch.size()) break;
      const uint8_t value = patch[pos++];
      const uint8_t rle_size = patch[pos++];
      out.insert(out.end(), rle_size, value);
      out_pos += rle_size;
      advance = rle_size;
    }
    if (offset <= rom.size()) rom_pos = std::min(rom.size(), rom_pos + advance);
  }
  if (out_pos < out_size) append_available(out, rom, rom_pos, out_size - out_pos);
  out.resize(out_size);
  output = std::move(out);
  const bool skipped = ignore_checksum;
  return PatchReport{"APS", validates_header
                                 ? std::vector<PatchCheck>{check("ROM header", skipped)}
                                 : std::vector<PatchCheck>{}};
}

PatchReport apply_ebp(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  if (patch.size() < 5 || !(patch[0] == 'P' && patch[1] == 'A' && patch[2] == 'T' &&
                           patch[3] == 'C' && patch[4] == 'H')) {
    throw std::runtime_error("Not a valid EBP patch.");
  }
  PatchReport report = apply_ips(patch, rom, ignore_checksum, "EBP", output);
  report.format = "EBP";
  return report;
}

PatchReport apply_dps(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  if (patch.size() < 136) throw std::runtime_error("Patch file is too small or corrupted.");
  const Bytes header = read_at(patch, 0, 198);
  if (header[193] != 1) throw std::runtime_error("Not a valid DPS patch.");
  if (!ignore_checksum && le32(header, 194) != rom.size()) {
    throw std::runtime_error("ROM is not compatible with this patch.");
  }
  Bytes out;
  size_t pos = 198;
  while (pos + 5 <= patch.size()) {
    const uint8_t mode = patch[pos];
    const uint32_t offset = le32(patch, pos + 1);
    pos += 5;
    if (mode == 0) {
      if (pos + 8 > patch.size()) break;
      const uint32_t src_offset = le32(patch, pos);
      const uint32_t length = le32(patch, pos + 4);
      pos += 8;
      write_at(out, offset, read_at(rom, src_offset, length));
    } else if (mode == 1) {
      if (pos + 4 > patch.size()) break;
      const uint32_t length = le32(patch, pos);
      pos += 4;
      if (pos + length > patch.size()) break;
      write_at(out, offset, patch.data() + pos, length);
      pos += length;
    }
  }
  output = std::move(out);
  const bool skipped = ignore_checksum;
  return PatchReport{"DPS", {check("ROM size", skipped)}};
}

// ── Classic XDelta1 (simple stream) ──────────────────────────────────────────
uint64_t read_varlen128(const Bytes& patch, size_t& pos) {
  uint64_t value = 0;
  int shift = 0;
  while (true) {
    if (pos >= patch.size()) throw std::runtime_error("Truncated xdelta1 patch.");
    const uint8_t byte = patch[pos++];
    value |= static_cast<uint64_t>(byte & 0x7F) << shift;
    if ((byte & 0x80) == 0) break;
    shift += 7;
    if (shift > 63) throw std::runtime_error("Corrupt xdelta1 patch.");
  }
  return value;
}

PatchReport apply_xdelta1(const Bytes& patch, const Bytes& rom, Bytes& output,
                          bool ignore_checksum) {
  (void)ignore_checksum;
  if (patch.size() < 9) throw std::runtime_error("Patch file is too small or corrupted.");
  // Magic "%XDELTA%" (8 bytes) + version byte (0) for the classic simple stream.
  if (patch[8] != 0) {
    throw std::runtime_error(
        "Unsupported xdelta1 variant (xdelta 1.1 control format). Re-create the "
        "patch with xdelta3 or the classic xdelta1 stream.");
  }
  size_t pos = 9;
  Bytes out;
  while (pos < patch.size()) {
    const uint8_t ctrl = patch[pos++];
    const uint32_t cmd = ctrl & 0x03;
    uint64_t len = ctrl >> 2;
    if (len == 0) len = read_varlen128(patch, pos);
    if (cmd == 0) {  // RUN
      if (pos >= patch.size()) break;
      const uint8_t value = patch[pos++];
      out.insert(out.end(), static_cast<size_t>(len), value);
    } else if (cmd == 1) {  // ADD (literal bytes from the patch)
      const size_t take = std::min<size_t>(len, patch.size() - pos);
      out.insert(out.end(), patch.begin() + static_cast<std::ptrdiff_t>(pos),
                 patch.begin() + static_cast<std::ptrdiff_t>(pos + take));
      pos += take;
    } else if (cmd == 2) {  // COPY from source
      const uint64_t offset = read_varlen128(patch, pos);
      for (uint64_t i = 0; i < len; ++i) {
        const uint64_t src = offset + i;
        out.push_back(src < rom.size() ? rom[static_cast<size_t>(src)] : 0);
      }
    } else {
      throw std::runtime_error("Corrupt xdelta1 patch (invalid instruction).");
    }
  }
  output = std::move(out);
  return PatchReport{"xdelta1", {}};
}

// ── RUP (Ninja 2) ────────────────────────────────────────────────────────────
std::string hex_bytes(const Bytes& data, size_t offset, size_t length) {
  static const char* digits = "0123456789abcdef";
  std::string out;
  out.reserve(length * 2);
  for (size_t i = 0; i < length; ++i) {
    const uint8_t b = offset + i < data.size() ? data[offset + i] : 0;
    out.push_back(digits[b >> 4]);
    out.push_back(digits[b & 0x0F]);
  }
  return out;
}

uint64_t read_vlv(const Bytes& patch, size_t& pos) {
  if (pos >= patch.size()) throw std::runtime_error("Truncated RUP patch.");
  const uint8_t n = patch[pos++];
  if (n > 8) throw std::runtime_error("Corrupt RUP patch (VLV too large).");
  uint64_t value = 0;
  for (uint8_t i = 0; i < n; ++i) {
    if (pos >= patch.size()) throw std::runtime_error("Truncated RUP patch.");
    value |= static_cast<uint64_t>(patch[pos++]) << (i * 8);
  }
  return value;
}

struct RupRecord {
  uint64_t offset = 0;
  Bytes xor_data;
};

struct RupFile {
  uint64_t source_size = 0;
  uint64_t target_size = 0;
  std::string source_md5;
  std::string target_md5;
  char overflow_mode = 0;
  Bytes overflow_data;
  std::vector<RupRecord> records;
};

PatchReport apply_rup(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  if (patch.size() < 0x800 || std::string(reinterpret_cast<const char*>(patch.data()), 6) != "NINJA2") {
    throw std::runtime_error("Not a valid RUP patch.");
  }
  std::vector<RupFile> files;
  RupFile current;
  bool have_current = false;
  size_t pos = 0x800;
  while (pos < patch.size()) {
    const uint8_t command = patch[pos++];
    if (command == 0x01) {  // OPEN_NEW_FILE
      if (have_current) files.push_back(current);
      current = RupFile{};
      have_current = true;
      const uint64_t name_len = read_vlv(patch, pos);
      if (pos + name_len > patch.size()) throw std::runtime_error("Corrupt RUP patch.");
      pos += static_cast<size_t>(name_len);
      if (pos >= patch.size()) throw std::runtime_error("Corrupt RUP patch.");
      pos += 1;  // romType
      current.source_size = read_vlv(patch, pos);
      current.target_size = read_vlv(patch, pos);
      if (pos + 32 > patch.size()) throw std::runtime_error("Corrupt RUP patch.");
      current.source_md5 = hex_bytes(patch, pos, 16);
      pos += 16;
      current.target_md5 = hex_bytes(patch, pos, 16);
      pos += 16;
      if (current.source_size != current.target_size) {
        if (pos >= patch.size()) throw std::runtime_error("Corrupt RUP patch.");
        current.overflow_mode = static_cast<char>(patch[pos++]);
        if (current.overflow_mode != 'M' && current.overflow_mode != 'A')
          throw std::runtime_error("Corrupt RUP patch (overflow mode).");
        const uint64_t olen = read_vlv(patch, pos);
        if (pos + olen > patch.size()) throw std::runtime_error("Corrupt RUP patch.");
        current.overflow_data.assign(
            patch.begin() + static_cast<std::ptrdiff_t>(pos),
            patch.begin() + static_cast<std::ptrdiff_t>(pos + olen));
        pos += static_cast<size_t>(olen);
      }
    } else if (command == 0x02) {  // XOR_RECORD
      if (!have_current) throw std::runtime_error("Corrupt RUP patch (record before file).");
      RupRecord record;
      record.offset = read_vlv(patch, pos);
      const uint64_t len = read_vlv(patch, pos);
      if (pos + len > patch.size()) throw std::runtime_error("Corrupt RUP patch.");
      record.xor_data.assign(
          patch.begin() + static_cast<std::ptrdiff_t>(pos),
          patch.begin() + static_cast<std::ptrdiff_t>(pos + len));
      pos += static_cast<size_t>(len);
      current.records.push_back(std::move(record));
    } else if (command == 0x00) {  // END
      if (have_current) files.push_back(current);
      break;
    } else {
      throw std::runtime_error("Corrupt RUP patch (invalid command).");
    }
  }
  if (files.empty()) throw std::runtime_error("Corrupt RUP patch (no files).");

  Md5 md5;
  if (!rom.empty()) md5.update(rom.data(), rom.size());
  const auto digest = md5.final();
  Bytes digest_bytes(digest.begin(), digest.end());
  const std::string rom_md5 = hex_bytes(digest_bytes, 0, 16);

  const RupFile* chosen = nullptr;
  bool undo = false;
  for (const auto& f : files) {
    if (f.source_md5 == rom_md5) { chosen = &f; undo = false; break; }
    if (f.target_md5 == rom_md5) { chosen = &f; undo = true; break; }
  }
  if (!chosen) {
    if (ignore_checksum) {
      chosen = &files[0];
      undo = false;
    } else {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
  }

  const uint64_t out_size = undo ? chosen->source_size : chosen->target_size;
  Bytes out(static_cast<size_t>(out_size), 0);
  const size_t copy = std::min<size_t>(rom.size(), out.size());
  if (copy) std::memcpy(out.data(), rom.data(), copy);
  for (const auto& record : chosen->records) {
    for (size_t j = 0; j < record.xor_data.size(); ++j) {
      const size_t at = static_cast<size_t>(record.offset) + j;
      if (at >= out.size()) break;
      const uint8_t src = at < rom.size() ? rom[at] : 0;
      out[at] = static_cast<uint8_t>(src ^ record.xor_data[j]);
    }
  }
  if (chosen->overflow_mode == 'A' && !undo) {
    size_t at = static_cast<size_t>(chosen->source_size);
    for (uint8_t b : chosen->overflow_data) {
      if (at >= out.size()) break;
      out[at++] = static_cast<uint8_t>(b ^ 0xFF);
    }
  } else if (chosen->overflow_mode == 'M' && undo) {
    size_t at = static_cast<size_t>(chosen->target_size);
    for (uint8_t b : chosen->overflow_data) {
      if (at >= out.size()) break;
      out[at++] = static_cast<uint8_t>(b ^ 0xFF);
    }
  }
  output = std::move(out);
  return PatchReport{"RUP", {}};
}

// ── Paper Mario Star Rod (.mod / PMSR) ───────────────────────────────────────
bool yay0_decode(const Bytes& in, Bytes& out) {
  if (in.size() < 16 || std::string(reinterpret_cast<const char*>(in.data()), 4) != "Yay0")
    return false;
  auto be32 = [&](size_t o) -> uint32_t {
    return (static_cast<uint32_t>(in[o]) << 24) |
           (static_cast<uint32_t>(in[o + 1]) << 16) |
           (static_cast<uint32_t>(in[o + 2]) << 8) |
           static_cast<uint32_t>(in[o + 3]);
  };
  const uint32_t decompressed_size = be32(4);
  const uint32_t link_offset = be32(8);
  const uint32_t chunk_offset = be32(12);
  size_t link = 0x10 + link_offset;
  size_t chunk = 0x10 + chunk_offset;
  out.clear();
  out.reserve(decompressed_size);
  uint32_t mask = 0;
  int bits = 0;
  while (out.size() < decompressed_size) {
    if (bits == 0) {
      if (link + 4 > in.size()) return false;
      mask = (static_cast<uint32_t>(in[link]) << 24) |
             (static_cast<uint32_t>(in[link + 1]) << 16) |
             (static_cast<uint32_t>(in[link + 2]) << 8) |
             static_cast<uint32_t>(in[link + 3]);
      link += 4;
      bits = 32;
    }
    if (mask & 0x80000000u) {
      if (chunk >= in.size()) return false;
      out.push_back(in[chunk++]);
    } else {
      if (chunk + 2 > in.size()) return false;
      const uint8_t b1 = in[chunk++];
      const uint8_t b2 = in[chunk++];
      uint32_t count = b1 >> 4;
      const size_t disp = (static_cast<size_t>(b1 & 0x0F) << 8) | b2;
      if (count == 0) {
        if (chunk >= in.size()) return false;
        count = static_cast<uint32_t>(in[chunk++]) + 0x12;
      } else {
        count += 2;
      }
      for (uint32_t i = 0; i < count && out.size() < decompressed_size; ++i) {
        const size_t from = out.size() - disp - 1;
        out.push_back(from < out.size() ? out[from] : 0);
      }
    }
    mask <<= 1;
    --bits;
  }
  return true;
}

PatchReport apply_pmsr(const Bytes& patch, const Bytes& rom,
                       bool /*ignore_checksum*/, Bytes& output) {
  Bytes data = patch;
  if (patch.size() >= 4 &&
      std::string(reinterpret_cast<const char*>(patch.data()), 4) == "Yay0") {
    Bytes decoded;
    if (!yay0_decode(patch, decoded))
      throw std::runtime_error("Corrupt PMSR patch (Yay0 decompression failed).");
    data = std::move(decoded);
  }
  if (data.size() < 8 ||
      std::string(reinterpret_cast<const char*>(data.data()), 4) != "PMSR")
    throw std::runtime_error("Not a valid PMSR patch.");
  auto be32 = [&](const Bytes& d, size_t o) -> uint32_t {
    return (static_cast<uint32_t>(d[o]) << 24) |
           (static_cast<uint32_t>(d[o + 1]) << 16) |
           (static_cast<uint32_t>(d[o + 2]) << 8) |
           static_cast<uint32_t>(d[o + 3]);
  };
  size_t pos = 4;
  const uint32_t n_records = be32(data, pos);
  pos += 4;
  struct Rec {
    uint32_t offset;
    Bytes bytes;
  };
  std::vector<Rec> records;
  uint32_t target_size = 41943040;  // Paper Mario (USA) 1.0 size
  for (uint32_t i = 0; i < n_records; ++i) {
    if (pos + 8 > data.size()) throw std::runtime_error("Corrupt PMSR patch.");
    const uint32_t offset = be32(data, pos);
    pos += 4;
    const uint32_t length = be32(data, pos);
    pos += 4;
    if (pos + length > data.size()) throw std::runtime_error("Corrupt PMSR patch.");
    Rec rec;
    rec.offset = offset;
    rec.bytes.assign(data.begin() + static_cast<std::ptrdiff_t>(pos),
                     data.begin() + static_cast<std::ptrdiff_t>(pos + length));
    pos += length;
    if (offset + length > target_size) target_size = offset + length;
    records.push_back(std::move(rec));
  }
  Bytes out(target_size, 0);
  const size_t copy = std::min<size_t>(rom.size(), out.size());
  if (copy) std::memcpy(out.data(), rom.data(), copy);
  for (const auto& rec : records) {
    if (rec.offset + rec.bytes.size() <= out.size()) {
      std::memcpy(out.data() + rec.offset, rec.bytes.data(), rec.bytes.size());
    }
  }
  output = std::move(out);
  return PatchReport{"PMSR", {}};
}

// ── BSDiff (.bdf / bspatch) ──────────────────────────────────────────────────
int64_t bdf_offtin(const Bytes& d, size_t o) {
  uint64_t y = 0;
  for (int i = 7; i >= 0; --i) y = (y << 8) | d[o + static_cast<size_t>(i)];
  if (y & (1ULL << 63)) return -static_cast<int64_t>(y & ~(1ULL << 63));
  return static_cast<int64_t>(y);
}

PatchReport apply_bdf(const Bytes& patch, const Bytes& rom, bool ignore_checksum,
                      Bytes& output) {
  (void)ignore_checksum;
  if (patch.size() < 32 ||
      std::string(reinterpret_cast<const char*>(patch.data()), 8) != "BSDIFF40")
    throw std::runtime_error("Not a valid BSDiff patch.");
  const int64_t ctrl_size = bdf_offtin(patch, 8);
  const int64_t diff_size = bdf_offtin(patch, 16);
  const int64_t new_size = bdf_offtin(patch, 24);
  if (ctrl_size < 0 || diff_size < 0 || new_size < 0 ||
      static_cast<int64_t>(patch.size()) < 32 + ctrl_size + diff_size)
    throw std::runtime_error("Corrupt BSDiff patch.");
  Bytes ctrl, diff, extra;
  if (!bz2_decompress(patch.data() + 32, static_cast<size_t>(ctrl_size), ctrl) ||
      !bz2_decompress(patch.data() + 32 + ctrl_size, static_cast<size_t>(diff_size),
                      diff) ||
      !bz2_decompress(patch.data() + 32 + ctrl_size + diff_size,
                      patch.size() - 32 - static_cast<size_t>(ctrl_size) -
                          static_cast<size_t>(diff_size),
                      extra))
    throw std::runtime_error("Corrupt BSDiff patch (bzip2 decompression failed).");

  Bytes out;
  out.reserve(static_cast<size_t>(new_size));
  size_t cp = 0, dp = 0, ep = 0;
  int64_t oldpos = 0;
  while (cp + 24 <= ctrl.size()) {
    const int64_t add_len = bdf_offtin(ctrl, cp);
    cp += 8;
    const int64_t copy_len = bdf_offtin(ctrl, cp);
    cp += 8;
    const int64_t skip = bdf_offtin(ctrl, cp);
    cp += 8;
    for (int64_t i = 0; i < add_len; ++i) {
      const uint8_t b = dp < diff.size() ? diff[dp] : 0;
      ++dp;
      const uint8_t o =
          (oldpos >= 0 && static_cast<size_t>(oldpos) < rom.size())
              ? rom[static_cast<size_t>(oldpos)]
              : 0;
      out.push_back(static_cast<uint8_t>(o + b));
      ++oldpos;
    }
    for (int64_t i = 0; i < copy_len; ++i) {
      out.push_back(ep < extra.size() ? extra[ep] : 0);
      ++ep;
    }
    oldpos += skip;
  }
  if (static_cast<int64_t>(out.size()) > new_size)
    out.resize(static_cast<size_t>(new_size));
  output = std::move(out);
  return PatchReport{"BSDiff", {}};
}

PatchReport apply_xdelta(const Bytes& patch, const std::string& patch_path,
                         const std::string& rom_path,
                         const std::string& output_path, bool ignore_checksum,
                         ToolResolver* resolver) {
  if (patch.size() >= 8) {
    const std::string magic(reinterpret_cast<const char*>(patch.data()), 8);
    if (magic == "%XDELTA%") {
      const Bytes rom = read_all(rom_path);
      Bytes output;
      const PatchReport report = apply_xdelta1(patch, rom, output, ignore_checksum);
      write_all(output_path, output);
      return report;
    }
  }
  ToolResolver local;
  ToolResolver* tools = resolver ? resolver : &local;
  const std::string binary = tools->resolve("xdelta3");
  std::vector<std::string> args;
  args.reserve(6);
  args.emplace_back("-d");
  if (ignore_checksum) args.emplace_back("-n");
  args.emplace_back("-s");
  args.emplace_back(rom_path);
  args.emplace_back(patch_path);
  args.emplace_back(output_path);
  const ProcessResult result = run_process(binary, args, nullptr);
  if (!result.started || result.exit_code != 0) {
    const std::string err = !result.stderr_tail.empty() ? result.stderr_tail : result.error;
    if (err.find("source size") != std::string::npos) {
      throw std::runtime_error("ROM is not compatible with this patch.");
    }
    throw std::runtime_error("xdelta3 failed: " + trim(err));
  }
  const bool skipped = ignore_checksum;
  return PatchReport{"xdelta", {check("VCDIFF integrity", skipped)}};
}

}  // namespace

std::string patch_format_for_path(const std::string& path) {
  std::string ext = lower_ascii(to_utf8(from_utf8(path).extension()));
  if (!ext.empty() && ext.front() == '.') ext.erase(ext.begin());
  if (ext == "ips") return "IPS";
  if (ext == "ips32") return "IPS32";
  if (ext == "ups") return "UPS";
  if (ext == "bps") return "BPS";
  if (ext == "ppf") return "PPF";
  if (ext == "aps") return "APS";
  if (ext == "ebp") return "EBP";
  if (ext == "dps") return "DPS";
  if (ext == "xdelta" || ext == "xdelta3" || ext == "xd" || ext == "vcdiff") {
    return "xdelta";
  }
  if (ext == "rup") return "RUP";
  if (ext == "bdf" || ext == "bspatch") return "BSDiff";
  if (ext == "pmsr" || ext == "mod") return "PMSR";
  if (ext == "ssp") return "SSP (Saturn)";
  return {};
}

bool is_supported_patch(const std::string& path) {
  static const std::set<std::string> supported = {
      "ips", "ips32", "ups", "bps", "ppf", "aps", "ebp", "dps",
      "xdelta", "xdelta3", "xd", "vcdiff", "ssp", "rup", "bdf", "bspatch",
      "pmsr", "mod"};
  std::string ext = lower_ascii(to_utf8(from_utf8(path).extension()));
  if (!ext.empty() && ext.front() == '.') ext.erase(ext.begin());
  return supported.count(ext) > 0;
}

namespace {

std::string temp_base_for(const std::string& output_path) {
  fs::path parent = from_utf8(output_path).parent_path();
  if (parent.empty()) parent = fs::current_path();
  return to_utf8(parent);
}

PatchResult apply_patch_file(const std::string& patch_path,
                             const std::string& rom_path,
                             const std::string& output_path,
                             bool ignore_checksum, ToolResolver* resolver) {
  try {
    if (!ignore_checksum) {
      std::string manifest_error;
      if (!validate_patch_manifest(patch_path, rom_path, manifest_error)) {
        return PatchResult{false, {}, manifest_error};
      }
    }
    const Bytes patch = read_all(patch_path);
    const Bytes rom = read_all(rom_path);
    std::string ext = lower_ascii(to_utf8(from_utf8(patch_path).extension()));
    if (!ext.empty() && ext.front() == '.') ext.erase(ext.begin());

    PatchReport report;
    Bytes output;
    if (ext == "ips" || ext == "ips32") {
      report = apply_ips(patch, rom, ignore_checksum, ext == "ips32" ? "IPS32" : "IPS",
                         output);
    } else if (ext == "ups") {
      report = apply_ups(patch, rom, ignore_checksum, output);
    } else if (ext == "bps") {
      report = apply_bps(patch, rom, ignore_checksum, output);
    } else if (ext == "ppf") {
      report = apply_ppf(patch, rom, ignore_checksum, output);
    } else if (ext == "aps") {
      const bool n64 = patch.size() >= 5 && patch[0] == 'A' && patch[1] == 'P' &&
                       patch[2] == 'S' && patch[3] == '1' && patch[4] == '0';
      report = n64 ? apply_aps_n64(patch, rom, ignore_checksum, output)
                   : apply_aps_gba(patch, rom, ignore_checksum, output);
    } else if (ext == "ebp") {
      report = apply_ebp(patch, rom, ignore_checksum, output);
    } else if (ext == "dps") {
      report = apply_dps(patch, rom, ignore_checksum, output);
    } else if (ext == "xdelta" || ext == "xdelta3" || ext == "xd" ||
               ext == "vcdiff") {
      report = apply_xdelta(patch, patch_path, rom_path, output_path,
                            ignore_checksum, resolver);
      return PatchResult{true, report, {}};
    } else if (ext == "rup") {
      report = apply_rup(patch, rom, ignore_checksum, output);
    } else if (ext == "bdf" || ext == "bspatch") {
      report = apply_bdf(patch, rom, ignore_checksum, output);
    } else if (ext == "pmsr" || ext == "mod") {
      report = apply_pmsr(patch, rom, ignore_checksum, output);
    } else if (ext == "ssp") {
      throw std::runtime_error("SSP patches require the saturn-patcher plugin.");
    } else {
      throw std::runtime_error("Unknown patch format: ." + ext);
    }

    write_all(output_path, output);
    return PatchResult{true, report, {}};
  } catch (const std::exception& error) {
    return PatchResult{false, {}, error.what()};
  }
}

PatchResult apply_patch_to_archive(const std::string& patch_path,
                                   const std::string& rom_archive,
                                   const std::string& output_archive,
                                   bool ignore_checksum,
                                   ToolResolver* resolver,
                                   std::vector<fs::path>& temps) {
  const std::string work =
      create_temp_directory(temp_base_for(output_archive), "openrom-romzip-");
  if (work.empty()) {
    return PatchResult{false, {}, "Cannot create temporary directory."};
  }
  temps.push_back(from_utf8(work));
  const fs::path root = from_utf8(work) / "rom";
  std::string error;
  if (!extract_archive_safe(rom_archive, to_utf8(root), error, resolver)) {
    return PatchResult{false, {}, error};
  }
  const std::string rom = find_rom_in_directory(to_utf8(root));
  if (rom.empty()) {
    return PatchResult{false, {},
                       "No ROM file found inside archive: " + rom_archive};
  }
  const std::string patched = rom + ".openrom-patched";
  PatchResult step =
      apply_patch_file(patch_path, rom, patched, ignore_checksum, resolver);
  if (!step.success) {
    std::error_code ec;
    fs::remove(from_utf8(patched), ec);
    return step;
  }
  std::error_code ec;
  fs::remove(from_utf8(rom), ec);
  fs::rename(from_utf8(patched), from_utf8(rom), ec);
  if (ec) {
    return PatchResult{false, {},
                       "Cannot replace ROM inside archive: " + ec.message()};
  }
  if (!pack_directory_to_archive(to_utf8(root), output_archive, error,
                                 resolver)) {
    return PatchResult{false, {}, error};
  }
  return step;
}

}  // namespace

PatchResult apply_patch(const std::string& patch_path, const std::string& rom_path,
                        const std::string& output_path, bool ignore_checksum,
                        ToolResolver* resolver) {
  std::vector<fs::path> temps;
  auto cleanup = [&temps]() {
    for (const auto& dir : temps) {
      std::error_code ec;
      fs::remove_all(dir, ec);
    }
  };

  std::string effective_patch = patch_path;
  if (is_archive_path(patch_path)) {
    const std::string work =
        create_temp_directory(temp_base_for(output_path), "openrom-patchzip-");
    if (work.empty()) {
      return PatchResult{false, {}, "Cannot create temporary directory."};
    }
    temps.push_back(from_utf8(work));
    std::string error;
    if (!extract_archive_safe(patch_path, work, error, resolver)) {
      cleanup();
      return PatchResult{false, {}, error};
    }
    const std::vector<std::string> patches = find_patches_in_directory(work);
    if (patches.empty()) {
      cleanup();
      return PatchResult{false, {},
                         "No supported patch found in archive: " + patch_path};
    }
    effective_patch = patches.front();
  }

  PatchResult result;
  if (is_archive_path(rom_path)) {
    result = apply_patch_to_archive(effective_patch, rom_path, output_path,
                                    ignore_checksum, resolver, temps);
  } else {
    result = apply_patch_file(effective_patch, rom_path, output_path,
                              ignore_checksum, resolver);
  }
  cleanup();
  return result;
}

namespace {

Bytes make_fake_header(const std::string& type, uint64_t rom_size) {
  Bytes header;
  if (type == "smc" || type == "snes" || type == "sfc") {
    header.assign(512, 0);
  } else if (type == "ines" || type == "nes") {
    header.assign(16, 0);
    header[0] = 'N'; header[1] = 'E'; header[2] = 'S'; header[3] = 0x1A;
  } else if (type == "fds" || type == "fwnes") {
    header.assign(16, 0);
    header[0] = 'F'; header[1] = 'D'; header[2] = 'S'; header[3] = 0x1A;
    header[4] = static_cast<uint8_t>((rom_size / 65500) & 0xFF);
  } else if (type == "lnx" || type == "lynx") {
    header.assign(64, 0);
    header[0] = 'L'; header[1] = 'Y'; header[2] = 'N'; header[3] = 'X';
    const uint64_t pages = (rom_size + 0xFF) / 0x100;
    header[4] = static_cast<uint8_t>(pages & 0xFF);
    header[5] = static_cast<uint8_t>((pages >> 8) & 0xFF);
  } else {
    throw std::runtime_error(
        "Unknown header type '" + type + "' (expected smc, ines, fds or lnx).");
  }
  return header;
}

}  // namespace

namespace {

PatchChainResult patch_chain_archive(
    const std::string& rom_archive,
    const std::vector<std::string>& patch_paths, const std::string& dest,
    const PatchChainOptions& options, ToolResolver* resolver) {
  PatchChainResult result;
  std::error_code ec;
  const std::string work =
      create_temp_directory(temp_base_for(dest), "openrom-chainzip-");
  if (work.empty()) {
    result.error = "Cannot create temporary directory.";
    return result;
  }
  const fs::path root = from_utf8(work) / "rom";
  auto cleanup = [&work]() {
    std::error_code ec;
    fs::remove_all(from_utf8(work), ec);
  };
  std::string error;
  if (!extract_archive_safe(rom_archive, to_utf8(root), error, resolver)) {
    result.error = error;
    cleanup();
    return result;
  }
  const std::string rom = find_rom_in_directory(to_utf8(root));
  if (rom.empty()) {
    result.error = "No ROM file found inside archive: " + rom_archive;
    cleanup();
    return result;
  }
  const std::string patched = rom + ".openrom-chain-out";
  PatchChainOptions inner = options;
  inner.overwrite = false;
  PatchChainResult step =
      patch_chain(rom, patch_paths, patched, inner, resolver);
  if (!step.success) {
    result.error = step.error;
    fs::remove(from_utf8(patched), ec);
    cleanup();
    return result;
  }
  fs::remove(from_utf8(rom), ec);
  fs::rename(from_utf8(patched), from_utf8(rom), ec);
  if (ec) {
    result.error = "Cannot replace ROM inside archive: " + ec.message();
    cleanup();
    return result;
  }
  if (!pack_directory_to_archive(to_utf8(root), dest, error, resolver)) {
    result.error = error;
    cleanup();
    return result;
  }
  cleanup();
  result.success = true;
  result.format = step.format;
  result.steps = step.steps;
  result.output_path = dest;
  return result;
}

}  // namespace

PatchChainResult patch_chain(const std::string& rom_path,
                             const std::vector<std::string>& patch_paths,
                             const std::string& output_path,
                             const PatchChainOptions& options,
                             ToolResolver* resolver) {
  namespace fs = std::filesystem;
  PatchChainResult result;
  std::vector<fs::path> temps;
  auto cleanup = [&temps]() {
    for (const auto& temp : temps) {
      std::error_code ec;
      fs::remove_all(temp, ec);
    }
  };

  try {
    if (patch_paths.empty()) {
      result.error = "No patches provided.";
      return result;
    }
    if (!path_exists(from_utf8(rom_path))) {
      result.error = "ROM file not found: " + rom_path;
      return result;
    }

    std::vector<std::string> effective_patches;
    for (const auto& patch : patch_paths) {
      if (!is_archive_path(patch)) {
        effective_patches.push_back(patch);
        continue;
      }
      const std::string bundle_dir = create_temp_directory(
          temp_base_for(output_path.empty() ? rom_path : output_path),
          "openrom-patchbundle-");
      if (bundle_dir.empty()) {
        result.error = "Cannot create temporary directory.";
        cleanup();
        return result;
      }
      temps.push_back(from_utf8(bundle_dir));
      std::string bundle_error;
      if (!extract_archive_safe(patch, bundle_dir, bundle_error, resolver)) {
        result.error = bundle_error;
        cleanup();
        return result;
      }
      const std::vector<std::string> found =
          find_patches_in_directory(bundle_dir);
      if (found.empty()) {
        result.error = "No supported patch found in archive: " + patch;
        cleanup();
        return result;
      }
      effective_patches.insert(effective_patches.end(), found.begin(),
                               found.end());
    }
    if (effective_patches.empty()) {
      result.error = "No patches provided.";
      return result;
    }

    const std::string dest = options.overwrite ? rom_path : output_path;
    if (is_archive_path(rom_path)) {
      PatchChainResult archived = patch_chain_archive(
          rom_path, effective_patches, dest, options, resolver);
      cleanup();
      return archived;
    }
    const fs::path out = from_utf8(dest);
    fs::path workdir = out.parent_path();
    if (workdir.empty()) workdir = fs::current_path();
    std::error_code ec;
    fs::create_directories(workdir, ec);
    const std::string stem = out.filename().string();

    Bytes rom = read_all(rom_path);
    Bytes saved_header;
    size_t fake_header = 0;
    const std::string hm = lower_ascii(trim(options.header_mode));
    if (hm == "auto") {
      const auto info = detect_header(rom_path);
      if (info && info->has_header && info->header_size > 0 &&
          static_cast<size_t>(info->header_size) <= rom.size()) {
        saved_header.assign(rom.begin(), rom.begin() + info->header_size);
        rom.erase(rom.begin(), rom.begin() + info->header_size);
      }
    } else if (hm.rfind("add:", 0) == 0) {
      const Bytes hdr = make_fake_header(hm.substr(4), rom.size());
      fake_header = hdr.size();
      Bytes with = hdr;
      with.insert(with.end(), rom.begin(), rom.end());
      rom = std::move(with);
    } else if (hm == "strip") {
      const auto info = detect_header(rom_path);
      if (info && info->has_header && info->header_size > 0 &&
          static_cast<size_t>(info->header_size) <= rom.size()) {
        rom.erase(rom.begin(), rom.begin() + info->header_size);
      }
    }

    fs::path current = workdir / (stem + ".openrom-chain-0.tmp");
    temps.push_back(current);
    write_all(to_utf8(current), rom);

    for (size_t i = 0; i < effective_patches.size(); ++i) {
      fs::path next =
          workdir / (stem + ".openrom-chain-" + std::to_string(i + 1) + ".tmp");
      temps.push_back(next);
      const PatchResult step = apply_patch(effective_patches[i], to_utf8(current),
                                           to_utf8(next), options.ignore_checksum,
                                           resolver);
      if (!step.success) {
        result.error = step.error;
        cleanup();
        return result;
      }
      std::string fmt = step.report.format.empty()
                            ? patch_format_for_path(patch_paths[i])
                            : step.report.format;
      result.steps.push_back(fmt);
      result.format = fmt;
      current = next;
    }

    Bytes final_bytes = read_all(to_utf8(current));
    if (fake_header > 0) {
      if (final_bytes.size() >= fake_header) {
        final_bytes.erase(final_bytes.begin(), final_bytes.begin() + fake_header);
      } else {
        final_bytes.clear();
      }
    }
    if (options.fix_checksum) {
      const ChecksumFixResult cr =
          fix_checksum_bytes(final_bytes, options.checksum_system);
      if (!cr.error.empty()) {
        result.error = cr.error;
        cleanup();
        return result;
      }
    }
    if (!saved_header.empty()) {
      Bytes with = saved_header;
      with.insert(with.end(), final_bytes.begin(), final_bytes.end());
      final_bytes = std::move(with);
    }

    write_all(dest, final_bytes);
    result.output_path = dest;
    result.success = true;
    cleanup();
    return result;
  } catch (const std::exception& error) {
    result.error = error.what();
    cleanup();
    return result;
  }
}

std::string patch_output_path(const std::string& rom_path,
                              const std::string& patch_path,
                              const std::string& mode) {
  const fs::path rom = from_utf8(rom_path);
  const std::string dir = to_utf8(rom.parent_path());
  const std::string ext = to_utf8(rom.extension());
  const std::string stem = to_utf8(rom.stem());
  const std::string key = lower_ascii(trim(mode));
  std::string name;
  if (key == "patch") {
    std::string patch_stem = to_utf8(from_utf8(patch_path).stem());
    if (patch_stem.empty()) patch_stem = stem;
    name = patch_stem + ext;
  } else if (key == "patched") {
    name = stem + " (patched)" + ext;
  } else {
    name = stem + "_patched" + ext;
  }
  return dir.empty() ? name : to_utf8(from_utf8(dir) / from_utf8(name));
}

}  // namespace openrom
