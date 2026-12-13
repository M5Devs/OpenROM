#include "patch_builder.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "common.h"
#include "hash.h"
#include "nlohmann/json.hpp"
#include "process.h"
#include "tools.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;

constexpr size_t kIpsMaxSize = 0xFFFFFF;
constexpr size_t kApsChunkSize = 65536;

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

void put_be16(Bytes& out, uint16_t value) {
  out.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
  out.push_back(static_cast<uint8_t>(value & 0xFF));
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

uint32_t crc32_of(const Bytes& data) {
  Crc32 crc;
  if (!data.empty()) crc.update(data.data(), data.size());
  return crc.final();
}

uint16_t crc16_of(const Bytes& data, size_t offset, size_t length) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < length; ++i) {
    const uint8_t byte = offset + i < data.size() ? data[offset + i] : 0;
    crc ^= static_cast<uint16_t>(byte) << 8;
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc & 0x8000) ? static_cast<uint16_t>((crc << 1) ^ 0x1021)
                           : static_cast<uint16_t>(crc << 1);
    }
  }
  return crc;
}

std::string hex_lower(const uint8_t* data, size_t length) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string out;
  out.reserve(length * 2);
  for (size_t i = 0; i < length; ++i) {
    out.push_back(kHex[(data[i] >> 4) & 0xF]);
    out.push_back(kHex[data[i] & 0xF]);
  }
  return out;
}

Bytes read_all(const std::string& path, const std::string& label) {
  if (!fs::is_regular_file(from_utf8(path))) {
    throw std::runtime_error(label + " not found: " + path);
  }
  std::ifstream in(from_utf8(path), std::ios::binary);
  if (!in) throw std::runtime_error("Cannot read " + label + ": " + path);
  in.seekg(0, std::ios::end);
  const auto size = in.tellg();
  if (size < 0) throw std::runtime_error("Cannot read " + label + ": " + path);
  in.seekg(0, std::ios::beg);
  Bytes data(static_cast<size_t>(size));
  if (!data.empty()) {
    in.read(reinterpret_cast<char*>(data.data()),
            static_cast<std::streamsize>(data.size()));
    data.resize(static_cast<size_t>(in.gcount()));
  }
  return data;
}

void write_all(const std::string& path, const Bytes& data) {
  std::ofstream out(from_utf8(path), std::ios::binary | std::ios::trunc);
  if (!out) throw std::runtime_error("Cannot write output: " + path);
  if (!data.empty()) {
    out.write(reinterpret_cast<const char*>(data.data()),
              static_cast<std::streamsize>(data.size()));
  }
  if (!out) throw std::runtime_error("Cannot write output: " + path);
}

void report_progress(PatchBuildProgress callback, void* user_data, double value) {
  if (callback) callback(value, user_data);
}

void build_ips(const Bytes& original, const Bytes& modified, bool ips32,
               Bytes& patch) {
  if (!ips32 && (original.size() > kIpsMaxSize || modified.size() > kIpsMaxSize)) {
    throw std::runtime_error("File too large for IPS format. Use xdelta instead.");
  }

  if (ips32) {
    patch.insert(patch.end(), {'I', 'P', 'S', '3', '2'});
  } else {
    patch.insert(patch.end(), {'P', 'A', 'T', 'C', 'H'});
  }

  size_t pos = 0;
  const size_t target_len = modified.size();
  while (pos < target_len) {
    if (pos < original.size() && modified[pos] == original[pos]) {
      ++pos;
      continue;
    }

    size_t offset = pos;
    const uint32_t eof_magic = ips32 ? 0x45454F46u : 0x454F46u;
    if (offset == eof_magic && offset > 0) --offset;

    size_t end = offset;
    while (end < target_len && (end - offset) < 0xFFFF) {
      if (end < original.size() && modified[end] == original[end]) {
        bool keep_going = false;
        size_t lookahead = 1;
        while (lookahead < 3 && (end + lookahead) < target_len) {
          if ((end + lookahead) >= original.size() ||
              modified[end + lookahead] != original[end + lookahead]) {
            keep_going = true;
            break;
          }
          ++lookahead;
        }
        if (!keep_going) break;
      }
      ++end;
    }

    const size_t record_len = end - offset;
    if (record_len == 0) {
      pos = end + 1;
      continue;
    }

    bool is_rle = false;
    if (record_len >= 8) {
      const uint8_t value = modified[offset];
      is_rle = true;
      for (size_t i = offset + 1; i < end; ++i) {
        if (modified[i] != value) {
          is_rle = false;
          break;
        }
      }
    }

    if (ips32) {
      patch.push_back(static_cast<uint8_t>((offset >> 24) & 0xFF));
      patch.push_back(static_cast<uint8_t>((offset >> 16) & 0xFF));
    } else {
      patch.push_back(static_cast<uint8_t>((offset >> 16) & 0xFF));
    }
    patch.push_back(static_cast<uint8_t>((offset >> 8) & 0xFF));
    patch.push_back(static_cast<uint8_t>(offset & 0xFF));

    if (is_rle) {
      put_be16(patch, 0);
      put_be16(patch, static_cast<uint16_t>(record_len));
      patch.push_back(modified[offset]);
    } else {
      put_be16(patch, static_cast<uint16_t>(record_len));
      patch.insert(patch.end(), modified.begin() + static_cast<std::ptrdiff_t>(offset),
                   modified.begin() + static_cast<std::ptrdiff_t>(end));
    }
    pos = end;
  }

  if (ips32) {
    patch.insert(patch.end(), {'E', 'E', 'O', 'F'});
  } else {
    patch.insert(patch.end(), {'E', 'O', 'F'});
  }

  // IPS supports an optional trailing target size for truncation. Emit it
  // only when the target is shorter, so ordinary patches stay byte-compatible.
  if (modified.size() < original.size()) {
    if (ips32) {
      const uint32_t size = static_cast<uint32_t>(modified.size());
      patch.push_back(static_cast<uint8_t>((size >> 24) & 0xFF));
      patch.push_back(static_cast<uint8_t>((size >> 16) & 0xFF));
      patch.push_back(static_cast<uint8_t>((size >> 8) & 0xFF));
      patch.push_back(static_cast<uint8_t>(size & 0xFF));
    } else {
      const uint32_t size = static_cast<uint32_t>(modified.size());
      patch.push_back(static_cast<uint8_t>((size >> 16) & 0xFF));
      patch.push_back(static_cast<uint8_t>((size >> 8) & 0xFF));
      patch.push_back(static_cast<uint8_t>(size & 0xFF));
    }
  }
}

void build_bps(const Bytes& original, const Bytes& modified, Bytes& patch) {
  patch.insert(patch.end(), {'B', 'P', 'S', '1'});
  put_varint(patch, static_cast<uint32_t>(original.size()));
  put_varint(patch, static_cast<uint32_t>(modified.size()));
  put_varint(patch, 0);

  size_t pos = 0;
  const size_t mod_len = modified.size();
  const size_t orig_len = original.size();
  while (pos < mod_len) {
    size_t match_len = 0;
    while ((pos + match_len) < mod_len && (pos + match_len) < orig_len &&
           modified[pos + match_len] == original[pos + match_len]) {
      ++match_len;
    }
    if (match_len > 0) {
      const uint32_t action =
          static_cast<uint32_t>(((match_len - 1) << 2) | 0);
      put_varint(patch, action);
      pos += match_len;
    }

    if (pos < mod_len) {
      size_t diff_len = 0;
      while ((pos + diff_len) < mod_len &&
             ((pos + diff_len) >= orig_len ||
              modified[pos + diff_len] != original[pos + diff_len])) {
        ++diff_len;
      }
      if (diff_len > 0) {
        const uint32_t action =
            static_cast<uint32_t>(((diff_len - 1) << 2) | 1);
        put_varint(patch, action);
        patch.insert(patch.end(),
                     modified.begin() + static_cast<std::ptrdiff_t>(pos),
                     modified.begin() + static_cast<std::ptrdiff_t>(pos + diff_len));
        pos += diff_len;
      }
    }
  }

  put_le32(patch, crc32_of(original));
  put_le32(patch, crc32_of(modified));
  put_le32(patch, crc32_of(patch));
}

void build_ups(const Bytes& original, const Bytes& modified, Bytes& patch) {
  patch.insert(patch.end(), {'U', 'P', 'S', '1'});
  put_varint(patch, static_cast<uint32_t>(original.size()));
  put_varint(patch, static_cast<uint32_t>(modified.size()));

  size_t index = 0;
  uint32_t current_offset = 0;
  while (index < modified.size()) {
    const uint8_t original_byte =
        index < original.size() ? original[index] : 0;
    if ((original_byte ^ modified[index]) == 0) {
      ++index;
      continue;
    }

    put_varint(patch, static_cast<uint32_t>(index) - current_offset);
    current_offset = static_cast<uint32_t>(index);

    while (index < modified.size()) {
      const uint8_t source =
          index < original.size() ? original[index] : 0;
      const uint8_t value = source ^ modified[index];
      if (value == 0) break;
      patch.push_back(value);
      ++index;
      ++current_offset;
    }
    patch.push_back(0);
    ++current_offset;
  }

  put_le32(patch, crc32_of(original));
  put_le32(patch, crc32_of(modified));
  put_le32(patch, crc32_of(patch));
}

void build_ppf(const Bytes& original, const Bytes& modified,
               const std::string& description, int image_type, Bytes& patch) {
  patch.resize(60, 0);
  patch[0] = 'P';
  patch[1] = 'P';
  patch[2] = 'F';
  patch[3] = '3';

  const size_t desc_len = std::min<size_t>(description.size(), 48);
  for (size_t i = 0; i < desc_len; ++i) {
    patch[4 + i] = static_cast<uint8_t>(description[i]);
  }
  patch[52] = static_cast<uint8_t>(image_type & 0xFF);
  patch[53] = 0;
  patch[54] = 0;
  patch[55] = 0;

  size_t pos = 0;
  while (pos < modified.size()) {
    if (pos < original.size() && modified[pos] == original[pos]) {
      ++pos;
      continue;
    }

    const size_t offset = pos;
    size_t end = offset;
    while (end < modified.size() && (end - offset) < 255) {
      if (end < original.size() && modified[end] == original[end]) {
        bool keep_going = false;
        size_t lookahead = 1;
        while (lookahead < 4 && (end + lookahead) < modified.size()) {
          if ((end + lookahead) >= original.size() ||
              modified[end + lookahead] != original[end + lookahead]) {
            keep_going = true;
            break;
          }
          ++lookahead;
        }
        if (!keep_going) break;
      }
      ++end;
    }

    const size_t record_len = end - offset;
    if (record_len == 0) {
      pos = end + 1;
      continue;
    }

    put_le64(patch, offset);
    patch.push_back(static_cast<uint8_t>(record_len));
    patch.insert(patch.end(),
                 modified.begin() + static_cast<std::ptrdiff_t>(offset),
                 modified.begin() + static_cast<std::ptrdiff_t>(end));
    pos = end;
  }
}

void build_aps_gba(const Bytes& original, const Bytes& modified, Bytes& patch) {
  patch.insert(patch.end(), {'A', 'P', 'S', '1'});
  put_le32(patch, static_cast<uint32_t>(original.size()));
  put_le32(patch, static_cast<uint32_t>(modified.size()));

  const size_t max_len = std::max(original.size(), modified.size());
  for (size_t offset = 0; offset < max_len; offset += kApsChunkSize) {
    Bytes original_chunk(kApsChunkSize, 0);
    Bytes modified_chunk(kApsChunkSize, 0);
    if (offset < original.size()) {
      const size_t count =
          std::min(kApsChunkSize, original.size() - offset);
      std::copy_n(original.begin() + static_cast<std::ptrdiff_t>(offset), count,
                  original_chunk.begin());
    }
    if (offset < modified.size()) {
      const size_t count =
          std::min(kApsChunkSize, modified.size() - offset);
      std::copy_n(modified.begin() + static_cast<std::ptrdiff_t>(offset), count,
                  modified_chunk.begin());
    }

    bool has_diff = false;
    for (size_t i = 0; i < kApsChunkSize; ++i) {
      if (original_chunk[i] != modified_chunk[i]) {
        has_diff = true;
        break;
      }
    }
    if (!has_diff) continue;

    put_le32(patch, static_cast<uint32_t>(offset));
    put_le16(patch, crc16_of(original_chunk, 0, kApsChunkSize));
    put_le16(patch, crc16_of(modified_chunk, 0, kApsChunkSize));
    for (size_t i = 0; i < kApsChunkSize; ++i) {
      patch.push_back(static_cast<uint8_t>(original_chunk[i] ^ modified_chunk[i]));
    }
  }
}

void build_aps_n64(const Bytes& original, const Bytes& modified,
                   const std::string& description, Bytes& patch) {
  patch.insert(patch.end(), {'A', 'P', 'S', '1', '0'});
  const bool is_n64_header = original.size() >= 0x40;
  patch.push_back(is_n64_header ? 1 : 0);
  patch.push_back(0);  // encoding

  const size_t desc_len = std::min<size_t>(description.size(), 50);
  for (size_t i = 0; i < 50; ++i) {
    patch.push_back(i < desc_len ? static_cast<uint8_t>(description[i]) : 0);
  }

  if (is_n64_header) {
    const uint8_t first_byte = original[0];
    const uint8_t endianness = first_byte == 0x37 ? 0 : 1;
    uint16_t cart_id = 0;
    if (endianness == 1) {
      cart_id = static_cast<uint16_t>((original[0x3C] << 8) | original[0x3D]);
    } else {
      cart_id = static_cast<uint16_t>(original[0x3C] | (original[0x3D] << 8));
    }
    const uint8_t country =
        endianness == 1 ? original[0x3E] : original[0x3F];
    std::array<uint8_t, 8> crc{};
    std::copy_n(original.begin() + 0x10, 8, crc.begin());
    if (endianness == 0) {
      for (size_t i = 0; i + 1 < crc.size(); i += 2) {
        std::swap(crc[i], crc[i + 1]);
      }
    }
    patch.push_back(endianness);
    patch.push_back(static_cast<uint8_t>((cart_id >> 8) & 0xFF));
    patch.push_back(static_cast<uint8_t>(cart_id & 0xFF));
    patch.push_back(country);
    patch.insert(patch.end(), crc.begin(), crc.end());
    patch.insert(patch.end(), 5, 0);
  }

  put_le32(patch, static_cast<uint32_t>(modified.size()));

  size_t pos = 0;
  const size_t target_len = modified.size();
  while (pos < target_len) {
    if (pos < original.size() && modified[pos] == original[pos]) {
      ++pos;
      continue;
    }

    const size_t offset = pos;
    size_t end = offset;
    while (end < target_len && (end - offset) < 255) {
      if (end < original.size() && modified[end] == original[end]) {
        bool keep_going = false;
        size_t lookahead = 1;
        while (lookahead < 4 && (end + lookahead) < target_len) {
          if ((end + lookahead) >= original.size() ||
              modified[end + lookahead] != original[end + lookahead]) {
            keep_going = true;
            break;
          }
          ++lookahead;
        }
        if (!keep_going) break;
      }
      ++end;
    }

    const size_t record_len = end - offset;
    if (record_len == 0) {
      pos = end + 1;
      continue;
    }

    put_le32(patch, static_cast<uint32_t>(offset));
    bool is_rle = false;
    if (record_len >= 8) {
      const uint8_t value = modified[offset];
      is_rle = true;
      for (size_t i = offset + 1; i < end; ++i) {
        if (modified[i] != value) {
          is_rle = false;
          break;
        }
      }
    }
    if (is_rle) {
      patch.push_back(0);
      patch.push_back(modified[offset]);
      patch.push_back(static_cast<uint8_t>(record_len));
    } else {
      patch.push_back(static_cast<uint8_t>(record_len));
      patch.insert(patch.end(),
                   modified.begin() + static_cast<std::ptrdiff_t>(offset),
                   modified.begin() + static_cast<std::ptrdiff_t>(end));
    }
    pos = end;
  }
}

void build_xdelta(const std::string& original_path,
                  const std::string& modified_path,
                  const std::string& output_path, ToolResolver* resolver) {
  ToolResolver local;
  ToolResolver* tools = resolver ? resolver : &local;
  const std::string binary = tools->resolve("xdelta3");
  if (binary.empty()) {
    throw std::runtime_error("xdelta3 binary not found.");
  }
  const ProcessResult result =
      run_process(binary, {"-e", "-s", original_path, modified_path, output_path},
                  nullptr);
  if (!result.started || result.exit_code != 0) {
    const std::string err =
        !result.stderr_tail.empty() ? result.stderr_tail : result.error;
    throw std::runtime_error("xdelta3 creation failed: " + trim(err));
  }
}

nlohmann::json identity_json(const std::string& path, const Bytes& bytes) {
  Crc32 crc;
  if (!bytes.empty()) crc.update(bytes.data(), bytes.size());
  Sha256 sha;
  if (!bytes.empty()) sha.update(bytes.data(), bytes.size());
  const auto digest = sha.final();
  char crc_text[9];
  std::snprintf(crc_text, sizeof(crc_text), "%08x", crc.final());
  return {{"fileName", to_utf8(from_utf8(path).filename())},
          {"sizeBytes", static_cast<int64_t>(bytes.size())},
          {"crc32", crc_text},
          {"sha256", hex_lower(digest.data(), digest.size())}};
}

void write_manifest(const std::string& output_path,
                    const std::string& format,
                    const std::string& original_path,
                    const std::string& modified_path,
                    const Bytes& original, const Bytes& modified) {
  nlohmann::json manifest;
  manifest["schemaVersion"] = 1;
  manifest["format"] = format;
  manifest["baseRom"] = identity_json(original_path, original);
  manifest["targetRom"] = identity_json(modified_path, modified);
  const std::string text = manifest.dump(2) + "\n";
  write_all(output_path + ".json",
            Bytes(text.begin(), text.end()));
}

}  // namespace

std::string normalize_patch_build_format(const std::string& format) {
  const std::string key = lower_ascii(trim(format));
  if (key == "ips") return "ips";
  if (key == "ips32") return "ips32";
  if (key == "bps") return "bps";
  if (key == "ups") return "ups";
  if (key == "ppf" || key == "ppf3") return "ppf";
  if (key == "ebp") return "ebp";
  if (key == "aps-gba" || key == "aps_gba" || key == "aps (gba)" ||
      key == "apsgba") {
    return "aps-gba";
  }
  if (key == "aps-n64" || key == "aps_n64" || key == "aps (n64)" ||
      key == "apsn64" || key == "aps") {
    return "aps-n64";
  }
  if (key == "xdelta" || key == "xdelta3" || key == "xd" ||
      key == "vcdiff") {
    return "xdelta";
  }
  return {};
}

std::string patch_build_format_name(const std::string& format) {
  const std::string key = normalize_patch_build_format(format);
  if (key == "ips") return "IPS";
  if (key == "ips32") return "IPS32";
  if (key == "bps") return "BPS";
  if (key == "ups") return "UPS";
  if (key == "ppf") return "PPF";
  if (key == "ebp") return "EBP";
  if (key == "aps-gba") return "APS (GBA)";
  if (key == "aps-n64") return "APS (N64)";
  if (key == "xdelta") return "xdelta";
  return {};
}

bool build_patch(const std::string& original_path,
                 const std::string& modified_path,
                 const std::string& output_path, const std::string& format,
                 const PatchBuildOptions& options, PatchBuildResult& out,
                 PatchBuildProgress progress, void* user_data,
                 ToolResolver* resolver) {
  out = {};
  try {
    const std::string normalized = normalize_patch_build_format(format);
    if (normalized.empty()) {
      throw std::runtime_error("Unsupported patch format: " + format);
    }
    const Bytes original = read_all(original_path, "Original file");
    const Bytes modified = read_all(modified_path, "Modified file");

    report_progress(progress, user_data, 0);
    Bytes patch;
    if (normalized == "ips") {
      build_ips(original, modified, false, patch);
    } else if (normalized == "ips32") {
      build_ips(original, modified, true, patch);
    } else if (normalized == "bps") {
      build_bps(original, modified, patch);
    } else if (normalized == "ups") {
      build_ups(original, modified, patch);
    } else if (normalized == "ppf") {
      build_ppf(original, modified, options.description, options.image_type,
                patch);
    } else if (normalized == "ebp") {
      build_ips(original, modified, false, patch);
    } else if (normalized == "aps-gba") {
      build_aps_gba(original, modified, patch);
    } else if (normalized == "aps-n64") {
      build_aps_n64(original, modified, options.description, patch);
    } else if (normalized == "xdelta") {
      build_xdelta(original_path, modified_path, output_path, resolver);
    }

    if (normalized != "xdelta") {
      write_all(output_path, patch);
    } else if (!fs::is_regular_file(from_utf8(output_path))) {
      throw std::runtime_error("xdelta3 did not create the output patch.");
    }

    if (options.write_manifest) {
      write_manifest(output_path, patch_build_format_name(normalized),
                     original_path, modified_path, original, modified);
    }

    out.success = true;
    out.format = patch_build_format_name(normalized);
    out.output_path = output_path;
    out.manifest_path = options.write_manifest ? output_path + ".json" : "";
    out.output_size = static_cast<int64_t>(fs::file_size(from_utf8(output_path)));
    report_progress(progress, user_data, 100);
    return true;
  } catch (const std::exception& error) {
    out.success = false;
    out.error = error.what();
    std::error_code ec;
    fs::remove(from_utf8(output_path), ec);
    fs::remove(from_utf8(output_path + ".json"), ec);
    return false;
  }
}

bool build_patch_batch(const std::string& original_path,
                       const std::vector<std::string>& modified_paths,
                       const std::string& output_dir, const std::string& format,
                       const PatchBuildOptions& options,
                       PatchBuildBatchResult& out, PatchBuildProgress progress,
                       void* user_data, ToolResolver* resolver) {
  out = {};
  try {
    const std::string normalized = normalize_patch_build_format(format);
    if (normalized.empty()) {
      throw std::runtime_error("Unsupported patch format: " + format);
    }
    if (modified_paths.empty()) {
      throw std::runtime_error("No modified ROMs provided.");
    }
    std::error_code ec;
    fs::create_directories(from_utf8(output_dir), ec);
    if (ec) {
      throw std::runtime_error("Cannot create output directory: " +
                               ec.message());
    }

    std::string extension = ".patch";
    if (normalized == "ips") extension = ".ips";
    else if (normalized == "ips32") extension = ".ips32";
    else if (normalized == "bps") extension = ".bps";
    else if (normalized == "ups") extension = ".ups";
    else if (normalized == "ppf") extension = ".ppf";
    else if (normalized == "ebp") extension = ".ebp";
    else if (normalized == "aps-gba" || normalized == "aps-n64") extension = ".aps";
    else if (normalized == "xdelta") extension = ".xdelta";

    struct ProgressContext {
      PatchBuildProgress callback;
      void* user_data;
      int base;
      int total;
    };
    auto relay = [](double percent, void* context) {
      auto* state = static_cast<ProgressContext*>(context);
      if (state->callback && state->total > 0) {
        const double overall =
            (state->base + percent / 100.0) / state->total * 100.0;
        state->callback(overall, state->user_data);
      }
    };

    const int total = static_cast<int>(modified_paths.size());
    for (int index = 0; index < total; ++index) {
      const std::string& modified = modified_paths[static_cast<size_t>(index)];
      PatchBuildBatchItem item;
      item.modified_path = modified;
      const std::string stem = to_utf8(from_utf8(modified).stem());
      const std::string out_path =
          to_utf8(from_utf8(output_dir) / from_utf8(stem + extension));
      ProgressContext context{progress, user_data, index, total};
      PatchBuildProgress relay_cb = nullptr;
      void* relay_ctx = nullptr;
      if (progress) {
        relay_cb = relay;
        relay_ctx = &context;
      }
      const bool ok = build_patch(original_path, modified, out_path, normalized,
                                  options, item.result, relay_cb, relay_ctx,
                                  resolver);
      if (ok) {
        ++out.built;
      } else {
        ++out.failed;
        if (out.error.empty()) out.error = item.result.error;
      }
      out.items.push_back(std::move(item));
    }
    out.success = out.built > 0;
    return out.success;
  } catch (const std::exception& error) {
    out.success = false;
    out.error = error.what();
    return false;
  }
}

bool validate_patch_manifest(const std::string& patch_path,
                             const std::string& rom_path, std::string& error) {
  const std::string manifest_path = patch_path + ".json";
  if (!fs::is_regular_file(from_utf8(manifest_path))) return true;

  try {
    std::ifstream in(from_utf8(manifest_path), std::ios::binary);
    if (!in) throw std::runtime_error("Cannot read patch manifest.");
    nlohmann::json manifest;
    in >> manifest;
    if (manifest.value("schemaVersion", 0) != 1) {
      throw std::runtime_error("Unsupported patch manifest schema.");
    }
    if (!manifest.contains("baseRom") || !manifest["baseRom"].is_object()) {
      throw std::runtime_error("Patch manifest is missing baseRom.");
    }
    const auto& base = manifest["baseRom"];
    const int64_t expected_size = base.value("sizeBytes", -1);
    const std::string expected_sha = base.value("sha256", "");
    std::string actual_sha;
    std::string hash_error;
    if (!sha256_file(rom_path, actual_sha, hash_error)) {
      throw std::runtime_error(hash_error);
    }
    const auto actual_size = static_cast<int64_t>(fs::file_size(from_utf8(rom_path)));
    if (actual_size != expected_size || lower_ascii(actual_sha) != lower_ascii(expected_sha)) {
      throw std::runtime_error(
          "Base ROM mismatch. The patch was built for a different source file.");
    }
    return true;
  } catch (const std::exception& e) {
    error = e.what();
    return false;
  }
}

}  // namespace openrom
