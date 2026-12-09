#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "hash.h"

namespace testutil {

inline void put16(std::vector<uint8_t>& out, uint16_t value) {
  out.push_back(static_cast<uint8_t>(value & 0xFF));
  out.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
}

inline void put32(std::vector<uint8_t>& out, uint32_t value) {
  for (int i = 0; i < 4; ++i) {
    out.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
  }
}

inline void write_raw_zip_entry(const std::filesystem::path& path,
                                const std::string& name,
                                const std::vector<uint8_t>& data) {
  openrom::Crc32 crc;
  if (!data.empty()) crc.update(data.data(), data.size());
  const uint32_t checksum = crc.final();

  std::vector<uint8_t> local;
  put32(local, 0x04034B50);
  put16(local, 20);
  put16(local, 0);
  put16(local, 0);
  put16(local, 0);
  put16(local, 0);
  put32(local, checksum);
  put32(local, static_cast<uint32_t>(data.size()));
  put32(local, static_cast<uint32_t>(data.size()));
  put16(local, static_cast<uint16_t>(name.size()));
  put16(local, 0);
  local.insert(local.end(), name.begin(), name.end());
  local.insert(local.end(), data.begin(), data.end());

  std::vector<uint8_t> central;
  put32(central, 0x02014B50);
  put16(central, 20);
  put16(central, 20);
  put16(central, 0);
  put16(central, 0);
  put16(central, 0);
  put16(central, 0);
  put32(central, checksum);
  put32(central, static_cast<uint32_t>(data.size()));
  put32(central, static_cast<uint32_t>(data.size()));
  put16(central, static_cast<uint16_t>(name.size()));
  put16(central, 0);
  put16(central, 0);
  put16(central, 0);
  put16(central, 0);
  put32(central, 0);
  put32(central, 0);
  central.insert(central.end(), name.begin(), name.end());

  std::vector<uint8_t> end;
  put32(end, 0x06054B50);
  put16(end, 0);
  put16(end, 0);
  put16(end, 1);
  put16(end, 1);
  put32(end, static_cast<uint32_t>(central.size()));
  put32(end, static_cast<uint32_t>(local.size()));
  put16(end, 0);

  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  out.write(reinterpret_cast<const char*>(local.data()),
            static_cast<std::streamsize>(local.size()));
  out.write(reinterpret_cast<const char*>(central.data()),
            static_cast<std::streamsize>(central.size()));
  out.write(reinterpret_cast<const char*>(end.data()),
            static_cast<std::streamsize>(end.size()));
}

}  // namespace testutil
