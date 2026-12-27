#include "rom_tools.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <vector>

#include "common.h"

namespace openrom {
namespace {

std::vector<uint8_t> read_rom(const fs::path& path) {
  std::ifstream input(path, std::ios::binary);
  if (!input) throw std::runtime_error("Cannot open ROM: " + to_utf8(path));
  return std::vector<uint8_t>(std::istreambuf_iterator<char>(input), {});
}

void write_rom(const fs::path& path, const std::vector<uint8_t>& data) {
  std::ofstream output(path, std::ios::binary | std::ios::trunc);
  if (!output) throw std::runtime_error("Cannot write ROM: " + to_utf8(path));
  output.write(reinterpret_cast<const char*>(data.data()),
               static_cast<std::streamsize>(data.size()));
  if (!output) throw std::runtime_error("Failed writing ROM: " + to_utf8(path));
}

fs::path output_path(const fs::path& source, const std::string& output_dir,
                     const std::string& extension) {
  const fs::path directory =
      output_dir.empty() ? source.parent_path() : from_utf8(output_dir);
  std::error_code ec;
  fs::create_directories(directory, ec);
  if (ec) throw std::runtime_error("Cannot create output directory: " + ec.message());
  return directory / from_utf8(to_utf8(source.stem()) + "." + extension);
}

bool magic(const std::vector<uint8_t>& bytes,
           const std::array<uint8_t, 4>& value) {
  return bytes.size() >= value.size() &&
         std::equal(value.begin(), value.end(), bytes.begin());
}

}  // namespace

std::string transform_rom_file(const std::string& path,
                               const std::string& output_dir,
                               const std::string& operation) {
  const fs::path source = from_utf8(path);
  if (!fs::is_regular_file(source))
    throw std::runtime_error("ROM file not found: " + path);
  const std::string op = lower_ascii(operation);
  std::vector<uint8_t> bytes = read_rom(source);
  if (op == "smd-to-md") {
    if (bytes.size() < 512 || bytes[0] != 0x03)
      throw std::runtime_error("Input is not a supported SMD image.");
    const size_t encoded_size = bytes.size() - 512;
    if (encoded_size % 2 != 0)
      throw std::runtime_error("SMD payload has an incomplete byte pair.");
    std::vector<uint8_t> decoded(encoded_size);
    for (size_t block = 0; block < encoded_size; block += 0x4000) {
      const size_t count = std::min<size_t>(0x4000, encoded_size - block);
      if (count % 2 != 0)
        throw std::runtime_error("SMD block has an incomplete byte pair.");
      const size_t half = count / 2;
      const size_t in = 512 + block;
      for (size_t i = 0; i < half; ++i) {
        decoded[block + i * 2] = bytes[in + half + i];
        decoded[block + i * 2 + 1] = bytes[in + i];
      }
    }
    const fs::path target = output_path(source, output_dir, "md");
    write_rom(target, decoded);
    return to_utf8(target);
  }
  if (op == "md-to-smd") {
    if (bytes.size() % 2 != 0)
      throw std::runtime_error("Mega Drive ROM size must be an even number of bytes.");
    std::vector<uint8_t> encoded(512 + bytes.size());
    encoded[0] = 0x03;
    encoded[8] = 0xAA;
    encoded[9] = 0xBB;
    encoded[10] = 0x06;
    encoded[11] = 0x04;
    for (size_t block = 0; block < bytes.size(); block += 0x4000) {
      const size_t count = std::min<size_t>(0x4000, bytes.size() - block);
      if (count % 2 != 0)
        throw std::runtime_error("Mega Drive ROM block has an incomplete byte pair.");
      const size_t half = count / 2;
      const size_t out = 512 + block;
      for (size_t i = 0; i < half; ++i) {
        encoded[out + i] = bytes[block + i * 2 + 1];
        encoded[out + half + i] = bytes[block + i * 2];
      }
    }
    const fs::path target = output_path(source, output_dir, "smd");
    write_rom(target, encoded);
    return to_utf8(target);
  }
  if (op.rfind("n64-to-", 0) == 0) {
    const std::string target_order = op.substr(7);
    if (target_order != "z64" && target_order != "v64" && target_order != "n64")
      throw std::runtime_error("N64 target order must be z64, v64 or n64.");
    if (bytes.size() < 4 || bytes.size() % 4 != 0)
      throw std::runtime_error("N64 ROM size must be a multiple of four bytes.");
    const std::array<uint8_t, 4> z64{{0x80, 0x37, 0x12, 0x40}};
    const std::array<uint8_t, 4> v64{{0x37, 0x80, 0x40, 0x12}};
    const std::array<uint8_t, 4> n64{{0x40, 0x12, 0x37, 0x80}};
    const std::string source_order =
        magic(bytes, z64) ? "z64" : (magic(bytes, v64) ? "v64" :
                                     (magic(bytes, n64) ? "n64" : ""));
    if (source_order.empty())
      throw std::runtime_error("N64 byte-order magic was not recognized.");
    for (size_t i = 0; i < bytes.size(); i += 4) {
      if (source_order == "v64") std::swap(bytes[i], bytes[i + 1]), std::swap(bytes[i + 2], bytes[i + 3]);
      if (source_order == "n64") std::reverse(bytes.begin() + i, bytes.begin() + i + 4);
    }
    for (size_t i = 0; i < bytes.size(); i += 4) {
      if (target_order == "v64") std::swap(bytes[i], bytes[i + 1]), std::swap(bytes[i + 2], bytes[i + 3]);
      if (target_order == "n64") std::reverse(bytes.begin() + i, bytes.begin() + i + 4);
    }
    const fs::path target = output_path(source, output_dir, target_order);
    if (fs::absolute(source).lexically_normal() ==
        fs::absolute(target).lexically_normal())
      throw std::runtime_error("The requested byte order matches the source file.");
    write_rom(target, bytes);
    return to_utf8(target);
  }
  throw std::runtime_error("Unknown ROM transform: " + operation);
}

}  // namespace openrom
