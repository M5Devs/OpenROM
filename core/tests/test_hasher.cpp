#include "catch.hpp"

#include <string>
#include <vector>

#include "common.h"
#include "hash.h"
#include "test_util.h"

using namespace openrom;

namespace {

void collect_progress(double percent, void* user) {
  static_cast<std::vector<double>*>(user)->push_back(percent);
}

}  // namespace

TEST_CASE("hash matches the standard 123456789 vectors") {
  testutil::TempDir tmp("hash_vectors");
  const auto path = tmp.path / "vector.bin";
  testutil::write_bytes(path, {'1', '2', '3', '4', '5', '6', '7', '8', '9'});

  HashResult result;
  std::string error;
  REQUIRE(hash_file_impl(to_utf8(path), 1024 * 1024, result, nullptr, nullptr,
                         error));
  CHECK(result.crc32 == "CBF43926");
  CHECK(result.md5 == "25f9e794323b453885f5181f1b624d0b");
  CHECK(result.sha1 == "f7c3bc1d808e04732adf679965ccc34ca7ae3441");
  CHECK(result.sha256 ==
        "15e2b0d3c33891ebb0f1ef609ec419420c20e320ce94c65fbc8c3312448eb225");
  CHECK(result.size == 9);
  CHECK(result.size_human == "9.0 B");
}

TEST_CASE("chunked streaming equals a single shot across chunk sizes") {
  testutil::TempDir tmp("hash_chunks");
  std::vector<uint8_t> bytes(300 * 1024);
  for (size_t i = 0; i < bytes.size(); ++i) {
    bytes[i] = static_cast<uint8_t>(i % 256);
  }
  const auto path = tmp.path / "big.bin";
  testutil::write_bytes(path, bytes);

  HashResult whole, tiny, odd;
  std::string error;
  REQUIRE(hash_file_impl(to_utf8(path), bytes.size(), whole, nullptr, nullptr,
                         error));
  REQUIRE(hash_file_impl(to_utf8(path), 4096, tiny, nullptr, nullptr, error));
  REQUIRE(hash_file_impl(to_utf8(path), 7777, odd, nullptr, nullptr, error));

  for (const auto* result : {&whole, &tiny, &odd}) {
    CHECK(result->size == static_cast<int64_t>(bytes.size()));
    CHECK(result->crc32 == whole.crc32);
    CHECK(result->md5 == whole.md5);
    CHECK(result->sha1 == whole.sha1);
    CHECK(result->sha256 == whole.sha256);
  }
}

TEST_CASE("empty file yields canonical empty digests") {
  testutil::TempDir tmp("hash_empty");
  const auto path = tmp.path / "empty.bin";
  testutil::write_bytes(path, {});

  HashResult result;
  std::string error;
  REQUIRE(hash_file_impl(to_utf8(path), 4096, result, nullptr, nullptr, error));
  CHECK(result.crc32 == "00000000");
  CHECK(result.md5 == "d41d8cd98f00b204e9800998ecf8427e");
  CHECK(result.sha1 == "da39a3ee5e6b4b0d3255bfef95601890afd80709");
  CHECK(result.sha256 ==
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  CHECK(result.size == 0);
}

TEST_CASE("missing file reports an error") {
  testutil::TempDir tmp("hash_missing");
  HashResult result;
  std::string error;
  CHECK_FALSE(hash_file_impl(to_utf8(tmp.path / "nope.bin"), 4096, result,
                             nullptr, nullptr, error));
  CHECK(error.find("File not found") != std::string::npos);
}

TEST_CASE("progress is monotonic and ends at 100 percent") {
  testutil::TempDir tmp("hash_progress");
  const auto path = tmp.path / "progress.bin";
  testutil::write_bytes(path, std::vector<uint8_t>(200 * 1024, 7));

  std::vector<double> seen;
  HashResult result;
  std::string error;
  REQUIRE(hash_file_impl(to_utf8(path), 8192, result, collect_progress, &seen,
                         error));
  REQUIRE_FALSE(seen.empty());
  CHECK(seen.back() >= 99.999);
  CHECK(seen.back() <= 100.001);
  for (size_t i = 1; i < seen.size(); ++i) {
    CHECK(seen[i] >= seen[i - 1]);
  }
}

TEST_CASE("formatBytes renders human readable sizes") {
  CHECK(format_bytes(0) == "0.0 B");
  CHECK(format_bytes(512) == "512.0 B");
  CHECK(format_bytes(1024) == "1.0 KB");
  CHECK(format_bytes(1536) == "1.5 KB");
  CHECK(format_bytes(5 * 1024 * 1024) == "5.0 MB");
  CHECK(format_bytes(3LL * 1024 * 1024 * 1024) == "3.0 GB");
}
