#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace openrom {

class Crc32 {
 public:
  void update(const uint8_t* data, size_t length);
  uint32_t final() const;

 private:
  uint32_t state_ = 0xFFFFFFFFu;
};

class Md5 {
 public:
  void update(const uint8_t* data, size_t length);
  std::array<uint8_t, 16> final();

 private:
  void transform(const uint8_t block[64]);
  uint32_t a_ = 0x67452301u;
  uint32_t b_ = 0xEFCDAB89u;
  uint32_t c_ = 0x98BADCFEu;
  uint32_t d_ = 0x10325476u;
  uint64_t total_ = 0;
  uint8_t buffer_[64]{};
  size_t buffer_len_ = 0;
};

class Sha1 {
 public:
  void update(const uint8_t* data, size_t length);
  std::array<uint8_t, 20> final();

 private:
  void transform(const uint8_t block[64]);
  uint32_t h_[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u,
                    0xC3D2E1F0u};
  uint64_t total_ = 0;
  uint8_t buffer_[64]{};
  size_t buffer_len_ = 0;
};

class Sha256 {
 public:
  void update(const uint8_t* data, size_t length);
  std::array<uint8_t, 32> final();

 private:
  void transform(const uint8_t block[64]);
  uint32_t h_[8] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
                    0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
  uint64_t total_ = 0;
  uint8_t buffer_[64]{};
  size_t buffer_len_ = 0;
};

struct HashResult {
  std::string crc32;
  std::string md5;
  std::string sha1;
  std::string sha256;
  int64_t size = 0;
  std::string size_human;
};

bool hash_file_impl(const std::string& path, size_t chunk_size, HashResult& out,
                    void (*callback)(double, void*), void* user_data,
                    std::string& error);

bool sha256_file(const std::string& path, std::string& out_hex,
                 std::string& error);
bool crc32_file(const std::string& path, uint32_t& out_crc,
                std::string& error);

}  // namespace openrom
