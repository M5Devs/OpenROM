#include "catch.hpp"

#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "compressor.h"
#include "zip_test_util.h"
#include "test_util.h"
#include "tools.h"
#include "zip.h"

using namespace openrom;

namespace {

void make_malicious_zip(const testutil::fs::path& path,
                        const std::string& entry_name) {
  const std::vector<uint8_t> payload = {'m', 'a', 'l', 'i', 'c', 'i', 'o', 'u', 's'};
  testutil::write_raw_zip_entry(path, entry_name, payload);
}

}  // namespace

TEST_CASE("Compressor skips an already-7z file instead of failing") {
  testutil::TempDir tmp("compressor_7z");
  const auto sample = tmp.path / "sample.7z";
  testutil::write_bytes(sample, {1, 2, 3, 4, 5});

  Compressor compressor;
  CompressionJob job;
  job.filepath = sample.string();
  job.output_dir = tmp.path.string();
  job.format = "7z";
  CHECK(compressor.compress(job));
  CHECK(job.status == "Done");
  CHECK(job.error.find("already compressed") != std::string::npos);
}

TEST_CASE("Compressor creates and extracts a ZIP archive") {
  testutil::TempDir tmp("compressor_zip");
  const auto sample = tmp.path / "test_game.iso";
  std::vector<uint8_t> data(1024 * 100);
  for (size_t i = 0; i < data.size(); ++i) data[i] = static_cast<uint8_t>(i % 256);
  testutil::write_bytes(sample, data);

  Compressor compressor;
  CompressionJob compress_job;
  compress_job.filepath = sample.string();
  compress_job.output_dir = tmp.path.string();
  compress_job.format = "zip";
  REQUIRE(compressor.compress(compress_job));

  const auto zip_path = tmp.path / "test_game.zip";
  REQUIRE(testutil::fs::exists(zip_path));

  const auto extract_dir = tmp.path / "extracted";
  CompressionJob extract_job;
  extract_job.filepath = zip_path.string();
  extract_job.output_dir = extract_dir.string();
  extract_job.format = "extract";
  REQUIRE(compressor.extract(extract_job));

  const auto extracted = extract_dir / "test_game.iso";
  REQUIRE(testutil::fs::exists(extracted));
  CHECK(testutil::read_bytes(extracted) == data);
}

TEST_CASE("ZIP extraction rejects Zip Slip") {
  testutil::TempDir tmp("compressor_zipslip");
  const auto zip_path = tmp.path / "malicious.zip";
  make_malicious_zip(zip_path, "../evil.txt");

  std::string error;
  const bool ok = zip_extract_to_dir(zip_path.string(), (tmp.path / "out").string(),
                                     error);
  CHECK_FALSE(ok);
  CHECK(error.find("Zip Slip") != std::string::npos);
  CHECK_FALSE(testutil::fs::exists(tmp.path / "evil.txt"));
}

TEST_CASE("7z compression round-trip when 7-Zip is available") {
  ToolResolver resolver;
  if (resolver.seven_zip().empty()) return;

  testutil::TempDir tmp("compressor_7z_roundtrip");
  const auto sample = tmp.path / "sample.bin";
  const std::vector<uint8_t> data = {1, 2, 3, 4, 5, 6, 7, 8};
  testutil::write_bytes(sample, data);

  Compressor compressor;
  CompressionJob compress_job;
  compress_job.filepath = sample.string();
  compress_job.output_dir = tmp.path.string();
  compress_job.format = "7z";
  REQUIRE(compressor.compress(compress_job));

  const auto extract_dir = tmp.path / "extracted";
  CompressionJob extract_job;
  extract_job.filepath = (tmp.path / "sample.bin.7z").string();
  extract_job.output_dir = extract_dir.string();
  extract_job.format = "extract";
  REQUIRE(compressor.extract(extract_job));
  CHECK(testutil::read_bytes(extract_dir / "sample.bin") == data);
}
