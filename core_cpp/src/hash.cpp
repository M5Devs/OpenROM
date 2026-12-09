#include "hash.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <fstream>

#include "common.h"

namespace openrom {
namespace {

inline uint32_t rotl32(uint32_t value, uint32_t count) {
  return (value << count) | (value >> (32 - count));
}

inline uint32_t rotr32(uint32_t value, uint32_t count) {
  return (value >> count) | (value << (32 - count));
}

const std::array<uint32_t, 256>& crc_table() {
  static const std::array<uint32_t, 256> table = [] {
    std::array<uint32_t, 256> result{};
    for (uint32_t i = 0; i < 256; ++i) {
      uint32_t value = i;
      for (int bit = 0; bit < 8; ++bit) {
        value = (value & 1u) ? (0xEDB88320u ^ (value >> 1)) : (value >> 1);
      }
      result[i] = value;
    }
    return result;
  }();
  return table;
}

std::string hex_lower(const uint8_t* data, size_t length) {
  static const char* digits = "0123456789abcdef";
  std::string out;
  out.reserve(length * 2);
  for (size_t i = 0; i < length; ++i) {
    out.push_back(digits[data[i] >> 4]);
    out.push_back(digits[data[i] & 0x0F]);
  }
  return out;
}

}  // namespace

void Crc32::update(const uint8_t* data, size_t length) {
  const auto& table = crc_table();
  for (size_t i = 0; i < length; ++i) {
    state_ = table[(state_ ^ data[i]) & 0xFF] ^ (state_ >> 8);
  }
}

uint32_t Crc32::final() const { return state_ ^ 0xFFFFFFFFu; }

void Md5::update(const uint8_t* data, size_t length) {
  total_ += length;
  while (length > 0) {
    const size_t take = std::min(length, sizeof(buffer_) - buffer_len_);
    std::memcpy(buffer_ + buffer_len_, data, take);
    buffer_len_ += take;
    data += take;
    length -= take;
    if (buffer_len_ == sizeof(buffer_)) {
      transform(buffer_);
      buffer_len_ = 0;
    }
  }
}

void Md5::transform(const uint8_t block[64]) {
  static const uint32_t k[64] = {
      0xd76aa478u, 0xe8c7b756u, 0x242070dbu, 0xc1bdceeeu, 0xf57c0fafu,
      0x4787c62au, 0xa8304613u, 0xfd469501u, 0x698098d8u, 0x8b44f7afu,
      0xffff5bb1u, 0x895cd7beu, 0x6b901122u, 0xfd987193u, 0xa679438eu,
      0x49b40821u, 0xf61e2562u, 0xc040b340u, 0x265e5a51u, 0xe9b6c7aau,
      0xd62f105du, 0x02441453u, 0xd8a1e681u, 0xe7d3fbc8u, 0x21e1cde6u,
      0xc33707d6u, 0xf4d50d87u, 0x455a14edu, 0xa9e3e905u, 0xfcefa3f8u,
      0x676f02d9u, 0x8d2a4c8au, 0xfffa3942u, 0x8771f681u, 0x6d9d6122u,
      0xfde5380cu, 0xa4beea44u, 0x4bdecfa9u, 0xf6bb4b60u, 0xbebfbc70u,
      0x289b7ec6u, 0xeaa127fau, 0xd4ef3085u, 0x04881d05u, 0xd9d4d039u,
      0xe6db99e5u, 0x1fa27cf8u, 0xc4ac5665u, 0xf4292244u, 0x432aff97u,
      0xab9423a7u, 0xfc93a039u, 0x655b59c3u, 0x8f0ccc92u, 0xffeff47du,
      0x85845dd1u, 0x6fa87e4fu, 0xfe2ce6e0u, 0xa3014314u, 0x4e0811a1u,
      0xf7537e82u, 0xbd3af235u, 0x2ad7d2bbu, 0xeb86d391u};
  static const uint32_t s[64] = {
      7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
      5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20,
      4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
      6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};

  uint32_t m[16];
  for (int i = 0; i < 16; ++i) {
    m[i] = static_cast<uint32_t>(block[i * 4]) |
           (static_cast<uint32_t>(block[i * 4 + 1]) << 8) |
           (static_cast<uint32_t>(block[i * 4 + 2]) << 16) |
           (static_cast<uint32_t>(block[i * 4 + 3]) << 24);
  }

  uint32_t a = a_, b = b_, c = c_, d = d_;
  for (uint32_t i = 0; i < 64; ++i) {
    uint32_t f = 0;
    uint32_t g = 0;
    if (i < 16) {
      f = (b & c) | (~b & d);
      g = i;
    } else if (i < 32) {
      f = (d & b) | (~d & c);
      g = (5 * i + 1) % 16;
    } else if (i < 48) {
      f = b ^ c ^ d;
      g = (3 * i + 5) % 16;
    } else {
      f = c ^ (b | ~d);
      g = (7 * i) % 16;
    }
    const uint32_t tmp = d;
    d = c;
    c = b;
    b = b + rotl32(a + f + k[i] + m[g], s[i]);
    a = tmp;
  }
  a_ += a;
  b_ += b;
  c_ += c;
  d_ += d;
}

std::array<uint8_t, 16> Md5::final() {
  const uint64_t bit_length = total_ * 8;
  uint8_t padding[72]{};
  padding[0] = 0x80;
  const size_t pad_length = (buffer_len_ < 56) ? (56 - buffer_len_) : (120 - buffer_len_);
  update(padding, pad_length);
  uint8_t length[8];
  for (int i = 0; i < 8; ++i) {
    length[i] = static_cast<uint8_t>((bit_length >> (8 * i)) & 0xFF);
  }
  update(length, 8);

  std::array<uint8_t, 16> out{};
  const uint32_t words[4] = {a_, b_, c_, d_};
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      out[i * 4 + j] = static_cast<uint8_t>((words[i] >> (8 * j)) & 0xFF);
    }
  }
  return out;
}

void Sha1::update(const uint8_t* data, size_t length) {
  total_ += length;
  while (length > 0) {
    const size_t take = std::min(length, sizeof(buffer_) - buffer_len_);
    std::memcpy(buffer_ + buffer_len_, data, take);
    buffer_len_ += take;
    data += take;
    length -= take;
    if (buffer_len_ == sizeof(buffer_)) {
      transform(buffer_);
      buffer_len_ = 0;
    }
  }
}

void Sha1::transform(const uint8_t block[64]) {
  uint32_t w[80];
  for (int i = 0; i < 16; ++i) {
    w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
           (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
           (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
           static_cast<uint32_t>(block[i * 4 + 3]);
  }
  for (int i = 16; i < 80; ++i) {
    w[i] = rotl32(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
  }

  uint32_t a = h_[0], b = h_[1], c = h_[2], d = h_[3], e = h_[4];
  for (int i = 0; i < 80; ++i) {
    uint32_t f = 0;
    uint32_t k = 0;
    if (i < 20) {
      f = (b & c) | (~b & d);
      k = 0x5A827999u;
    } else if (i < 40) {
      f = b ^ c ^ d;
      k = 0x6ED9EBA1u;
    } else if (i < 60) {
      f = (b & c) | (b & d) | (c & d);
      k = 0x8F1BBCDCu;
    } else {
      f = b ^ c ^ d;
      k = 0xCA62C1D6u;
    }
    const uint32_t tmp = rotl32(a, 5) + f + e + k + w[i];
    e = d;
    d = c;
    c = rotl32(b, 30);
    b = a;
    a = tmp;
  }
  h_[0] += a;
  h_[1] += b;
  h_[2] += c;
  h_[3] += d;
  h_[4] += e;
}

std::array<uint8_t, 20> Sha1::final() {
  const uint64_t bit_length = total_ * 8;
  uint8_t padding[72]{};
  padding[0] = 0x80;
  const size_t pad_length = (buffer_len_ < 56) ? (56 - buffer_len_) : (120 - buffer_len_);
  update(padding, pad_length);
  uint8_t length[8];
  for (int i = 0; i < 8; ++i) {
    length[7 - i] = static_cast<uint8_t>((bit_length >> (8 * i)) & 0xFF);
  }
  update(length, 8);

  std::array<uint8_t, 20> out{};
  for (int i = 0; i < 5; ++i) {
    for (int j = 0; j < 4; ++j) {
      out[i * 4 + j] = static_cast<uint8_t>((h_[i] >> (24 - 8 * j)) & 0xFF);
    }
  }
  return out;
}

void Sha256::update(const uint8_t* data, size_t length) {
  total_ += length;
  while (length > 0) {
    const size_t take = std::min(length, sizeof(buffer_) - buffer_len_);
    std::memcpy(buffer_ + buffer_len_, data, take);
    buffer_len_ += take;
    data += take;
    length -= take;
    if (buffer_len_ == sizeof(buffer_)) {
      transform(buffer_);
      buffer_len_ = 0;
    }
  }
}

void Sha256::transform(const uint8_t block[64]) {
  static const uint32_t k[64] = {
      0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu,
      0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u, 0xd807aa98u, 0x12835b01u,
      0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u,
      0xc19bf174u, 0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
      0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau, 0x983e5152u,
      0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u,
      0x06ca6351u, 0x14292967u, 0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu,
      0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
      0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u,
      0xd6990624u, 0xf40e3585u, 0x106aa070u, 0x19a4c116u, 0x1e376c08u,
      0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu,
      0x682e6ff3u, 0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
      0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u};

  uint32_t w[64];
  for (int i = 0; i < 16; ++i) {
    w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
           (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
           (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
           static_cast<uint32_t>(block[i * 4 + 3]);
  }
  for (int i = 16; i < 64; ++i) {
    const uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
    const uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
    w[i] = w[i - 16] + s0 + w[i - 7] + s1;
  }

  uint32_t a = h_[0], b = h_[1], c = h_[2], d = h_[3];
  uint32_t e = h_[4], f = h_[5], g = h_[6], h = h_[7];
  for (int i = 0; i < 64; ++i) {
    const uint32_t s1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
    const uint32_t ch = (e & f) ^ (~e & g);
    const uint32_t temp1 = h + s1 + ch + k[i] + w[i];
    const uint32_t s0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
    const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
    const uint32_t temp2 = s0 + maj;
    h = g;
    g = f;
    f = e;
    e = d + temp1;
    d = c;
    c = b;
    b = a;
    a = temp1 + temp2;
  }
  h_[0] += a;
  h_[1] += b;
  h_[2] += c;
  h_[3] += d;
  h_[4] += e;
  h_[5] += f;
  h_[6] += g;
  h_[7] += h;
}

std::array<uint8_t, 32> Sha256::final() {
  const uint64_t bit_length = total_ * 8;
  uint8_t padding[72]{};
  padding[0] = 0x80;
  const size_t pad_length = (buffer_len_ < 56) ? (56 - buffer_len_) : (120 - buffer_len_);
  update(padding, pad_length);
  uint8_t length[8];
  for (int i = 0; i < 8; ++i) {
    length[7 - i] = static_cast<uint8_t>((bit_length >> (8 * i)) & 0xFF);
  }
  update(length, 8);

  std::array<uint8_t, 32> out{};
  for (int i = 0; i < 8; ++i) {
    for (int j = 0; j < 4; ++j) {
      out[i * 4 + j] = static_cast<uint8_t>((h_[i] >> (24 - 8 * j)) & 0xFF);
    }
  }
  return out;
}

bool hash_file_impl(const std::string& path, size_t chunk_size, HashResult& out,
                    void (*callback)(double, void*), void* user_data,
                    std::string& error) {
  const fs::path file_path = from_utf8(path);
  if (!path_exists(file_path)) {
    error = "File not found: " + path;
    return false;
  }

  std::ifstream in(file_path, std::ios::binary);
  if (!in) {
    error = "File not found: " + path;
    return false;
  }
  in.seekg(0, std::ios::end);
  const auto end = in.tellg();
  if (end < 0) {
    error = "Failed to read file: " + path;
    return false;
  }
  const uint64_t total = static_cast<uint64_t>(end);
  in.seekg(0, std::ios::beg);

  Crc32 crc;
  Md5 md5;
  Sha1 sha1;
  Sha256 sha256;

  std::vector<uint8_t> buffer(std::max<size_t>(chunk_size, 1));
  uint64_t read_total = 0;
  while (in) {
    in.read(reinterpret_cast<char*>(buffer.data()),
            static_cast<std::streamsize>(buffer.size()));
    const auto got = in.gcount();
    if (got <= 0) break;
    const auto count = static_cast<size_t>(got);
    crc.update(buffer.data(), count);
    md5.update(buffer.data(), count);
    sha1.update(buffer.data(), count);
    sha256.update(buffer.data(), count);
    read_total += count;
    if (callback && total > 0) {
      callback(static_cast<double>(read_total) / static_cast<double>(total) * 100.0,
               user_data);
    }
  }
  if (in.bad()) {
    error = "Failed to read file: " + path;
    return false;
  }

  const uint32_t crc_value = crc.final();
  char crc_text[9];
  std::snprintf(crc_text, sizeof(crc_text), "%08X", crc_value);
  const auto md5_bytes = md5.final();
  const auto sha1_bytes = sha1.final();
  const auto sha256_bytes = sha256.final();

  out.crc32 = crc_text;
  out.md5 = hex_lower(md5_bytes.data(), md5_bytes.size());
  out.sha1 = hex_lower(sha1_bytes.data(), sha1_bytes.size());
  out.sha256 = hex_lower(sha256_bytes.data(), sha256_bytes.size());
  out.size = static_cast<int64_t>(total);
  out.size_human = format_bytes(out.size);
  return true;
}

bool sha256_file(const std::string& path, std::string& out_hex,
                 std::string& error) {
  std::ifstream in(from_utf8(path), std::ios::binary);
  if (!in) {
    error = "File not found: " + path;
    return false;
  }
  Sha256 sha;
  std::vector<uint8_t> buffer(1024 * 1024);
  while (in) {
    in.read(reinterpret_cast<char*>(buffer.data()),
            static_cast<std::streamsize>(buffer.size()));
    const auto got = in.gcount();
    if (got <= 0) break;
    sha.update(buffer.data(), static_cast<size_t>(got));
  }
  if (in.bad()) {
    error = "Failed to read file: " + path;
    return false;
  }
  const auto digest = sha.final();
  out_hex = hex_lower(digest.data(), digest.size());
  return true;
}

bool crc32_file(const std::string& path, uint32_t& out_crc,
                std::string& error) {
  std::ifstream in(from_utf8(path), std::ios::binary);
  if (!in) {
    error = "File not found: " + path;
    return false;
  }
  Crc32 crc;
  std::vector<uint8_t> buffer(1024 * 1024);
  while (in) {
    in.read(reinterpret_cast<char*>(buffer.data()),
            static_cast<std::streamsize>(buffer.size()));
    const auto got = in.gcount();
    if (got <= 0) break;
    crc.update(buffer.data(), static_cast<size_t>(got));
  }
  if (in.bad()) {
    error = "Failed to read file: " + path;
    return false;
  }
  out_crc = crc.final();
  return true;
}

}  // namespace openrom
