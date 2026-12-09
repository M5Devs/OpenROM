#include "catch.hpp"

#include <string>
#include <vector>

#include "common.h"
#include "modules.h"
#include "test_util.h"

using namespace openrom;

namespace {

std::string write_cue(const testutil::fs::path& dir, const std::string& name,
                      const std::string& content, bool crlf = false,
                      bool bom = false) {
  std::string body = content;
  if (crlf) {
    std::string converted;
    for (char c : body) {
      if (c == '\n') converted += "\r\n";
      else converted.push_back(c);
    }
    body = converted;
  }
  std::vector<uint8_t> bytes;
  if (bom) bytes = {0xEF, 0xBB, 0xBF};
  bytes.insert(bytes.end(), body.begin(), body.end());
  const auto path = dir / name;
  testutil::write_bytes(path, bytes);
  return to_utf8(path);
}

}  // namespace

TEST_CASE("parseCue handles apostrophes parentheses and unicode") {
  testutil::TempDir tmp("cue_parse");
  CHECK(parse_cue(write_cue(tmp.path, "a.cue",
                            "FILE \"Tony Hawk's Pro Skater 2 (USA) (Track 1).bin\" BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n"))
            [0]
            .rel_file == "Tony Hawk's Pro Skater 2 (USA) (Track 1).bin");
  CHECK(parse_cue(write_cue(tmp.path, "b.cue",
                            "FILE \"Pokémon (Europe) (Track 1).bin\" BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n"))
            [0]
            .rel_file == "Pokémon (Europe) (Track 1).bin");
}

TEST_CASE("parseCue accepts lowercase quotes and bare names") {
  testutil::TempDir tmp("cue_parse_quotes");
  CHECK(parse_cue(write_cue(tmp.path, "c.cue",
                            "file \"lower.bin\" BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n"))
            [0]
            .rel_file == "lower.bin");
  CHECK(parse_cue(write_cue(tmp.path, "d.cue",
                            "FILE 'single quoted name.bin' BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n"))
            [0]
            .rel_file == "single quoted name.bin");
  CHECK(parse_cue(write_cue(tmp.path, "e.cue",
                            "FILE bare-name.bin BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n"))
            [0]
            .rel_file == "bare-name.bin");
  CHECK(parse_cue(write_cue(tmp.path, "f.cue",
                            "FILE \"Bob's 'great' game.bin\" BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n"))
            [0]
            .rel_file == "Bob's 'great' game.bin");
}

TEST_CASE("parseCue handles CRLF and a UTF-8 BOM") {
  testutil::TempDir tmp("cue_parse_encoding");
  CHECK(parse_cue(write_cue(tmp.path, "g.cue",
                            "FILE \"crlf name.bin\" BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n",
                            true))
            [0]
            .rel_file == "crlf name.bin");
  CHECK(parse_cue(write_cue(tmp.path, "h.cue",
                            "FILE \"bom name.bin\" BINARY\n"
                            "  TRACK 01 MODE1/2352\n"
                            "    INDEX 01 00:00:00\n",
                            false, true))
            [0]
            .rel_file == "bom name.bin");
}

TEST_CASE("parseCue rejects non BINARY file types") {
  testutil::TempDir tmp("cue_parse_wave");
  const auto path = write_cue(tmp.path, "i.cue",
                              "FILE \"audio.wav\" WAVE\n"
                              "  TRACK 01 AUDIO\n"
                              "    INDEX 01 00:00:00\n");
  try {
    parse_cue(path);
    FAIL("expected a runtime_error");
  } catch (const std::runtime_error& error) {
    CHECK(std::string(error.what()).find("WAVE") != std::string::npos);
  }
}

TEST_CASE("mergeBins concatenates bytes and computes offsets") {
  testutil::TempDir tmp("cue_merge");
  std::vector<uint8_t> a(2352);
  for (size_t i = 0; i < a.size(); ++i) a[i] = static_cast<uint8_t>(i & 0xFF);
  std::vector<uint8_t> b(2352 * 2);
  for (size_t i = 0; i < b.size(); ++i) b[i] = static_cast<uint8_t>((i * 7) & 0xFF);
  testutil::write_bytes(tmp.path / "Tony Hawk's Pro Skater 2 (USA) (Track 1).bin", a);
  testutil::write_bytes(
      tmp.path / openrom::from_utf8("Pokémon (Europe) (Track 2).bin"), b);

  const auto cue = write_cue(tmp.path, "disc.cue",
                             "FILE \"Tony Hawk's Pro Skater 2 (USA) (Track 1).bin\" BINARY\n"
                             "  TRACK 01 MODE1/2352\n"
                             "    INDEX 01 00:00:00\n"
                             "FILE \"Pokémon (Europe) (Track 2).bin\" BINARY\n"
                             "  TRACK 02 MODE1/2352\n"
                             "    INDEX 01 00:00:00\n");
  const auto out = tmp.path / "out";
  testutil::fs::create_directories(out);
  const auto result = merge_bins(cue, to_utf8(out), nullptr, nullptr);

  const auto merged = testutil::read_bytes(testutil::fs::path(result.merged_bin_path));
  REQUIRE(merged.size() == a.size() + b.size());
  CHECK(std::vector<uint8_t>(merged.begin(), merged.begin() + a.size()) == a);
  CHECK(std::vector<uint8_t>(merged.begin() + a.size(), merged.end()) == b);

  const std::string merged_cue = testutil::read_text(result.merged_cue_path);
  CHECK(merged_cue.find("FILE \"disc_merged.bin\" BINARY") != std::string::npos);
  CHECK(merged_cue.find("TRACK 01 MODE1/2352") != std::string::npos);
  CHECK(merged_cue.find("INDEX 01 00:00:00") != std::string::npos);
  CHECK(merged_cue.find("TRACK 02 MODE1/2352") != std::string::npos);
  CHECK(merged_cue.find("INDEX 01 00:00:01") != std::string::npos);
}

TEST_CASE("mergeBins keeps INDEX offsets inside each track file") {
  testutil::TempDir tmp("cue_merge_indexes");
  testutil::write_bytes(tmp.path / "Game (Track 1).bin",
                        std::vector<uint8_t>(2352 * 1000, 0));
  testutil::write_bytes(tmp.path / "Game (Track 2).bin",
                        std::vector<uint8_t>(2352 * 300, 0));
  const auto cue = write_cue(tmp.path, "Game.cue",
                             "FILE \"Game (Track 1).bin\" BINARY\n"
                             "  TRACK 01 MODE2/2352\n"
                             "    INDEX 01 00:00:00\n"
                             "FILE \"Game (Track 2).bin\" BINARY\n"
                             "  TRACK 02 AUDIO\n"
                             "    INDEX 00 00:00:00\n"
                             "    INDEX 01 00:02:00\n");
  const auto out = tmp.path / "out";
  testutil::fs::create_directories(out);
  const auto merged_cue = testutil::read_text(
      merge_bins(cue, to_utf8(out), nullptr, nullptr).merged_cue_path);
  CHECK(merged_cue.find("INDEX 00 00:13:25") != std::string::npos);
  CHECK(merged_cue.find("INDEX 01 00:15:25") != std::string::npos);
}
