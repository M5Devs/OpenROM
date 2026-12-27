#include "catch.hpp"

#include <array>
#include <chrono>
#include <fstream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "common.h"
#include "openrom.h"
#include "test_util.h"

namespace {
void copy_result(int ok, const char* error = nullptr) {
  if (!ok) {
    char* detail = openrom_last_error_copy();
    const std::string message = detail ? detail : (error ? error : "unknown error");
    openrom_free_string(detail);
    throw std::runtime_error(message);
  }
}

std::vector<uint8_t> read_bytes(const std::string& path) {
  std::ifstream input(openrom::from_utf8(path), std::ios::binary);
  return std::vector<uint8_t>(std::istreambuf_iterator<char>(input), {});
}

std::mutex watch_log_mutex;
std::string watch_log;

void record_watch_log(const char* line, void*) {
  std::lock_guard<std::mutex> lock(watch_log_mutex);
  if (line) watch_log += line;
}
}  // namespace

TEST_CASE("Phase 2 C ABI creates ordered relative M3U playlists") {
  testutil::TempDir dir("openrom_phase2_m3u");
  testutil::write_bytes(dir.path / "Game (Disc 2).chd", {2});
  testutil::write_bytes(dir.path / "Game (Disc 1).chd", {1});
  const std::string first = openrom::to_utf8(dir.path / "Game (Disc 2).chd");
  const std::string second = openrom::to_utf8(dir.path / "Game (Disc 1).chd");
  const char* files[] = {first.c_str(), second.c_str()};
  char output[OPENROM_PATH_MAX]{};
  copy_result(openrom_generate_m3u(files, 2, openrom::to_utf8(dir.path).c_str(),
                                  1, output, sizeof(output)));
  const std::string playlist = openrom::to_utf8(dir.path / "Game.m3u");
  REQUIRE(std::string(output) == playlist);
  const std::vector<uint8_t> contents = read_bytes(playlist);
  const std::string text(contents.begin(), contents.end());
  CHECK(text.find("Game (Disc 1).chd") < text.find("Game (Disc 2).chd"));
  CHECK(text.find(dir.path.string()) == std::string::npos);
}

TEST_CASE("Phase 2 C ABI round-trips SMD and N64 byte orders") {
  testutil::TempDir dir("openrom_phase2_transforms");
  std::vector<uint8_t> raw(0x4000);
  for (size_t i = 0; i < raw.size(); ++i)
    raw[i] = static_cast<uint8_t>((i * 13) & 0xFF);
  testutil::write_bytes(dir.path / "game.md", raw);
  char output[OPENROM_PATH_MAX]{};
  const std::string input = openrom::to_utf8(dir.path / "game.md");
  copy_result(openrom_transform_rom_file(input.c_str(), openrom::to_utf8(dir.path).c_str(),
                                         "md-to-smd", output, sizeof(output)));
  const std::string smd = output;
  char decoded[OPENROM_PATH_MAX]{};
  copy_result(openrom_transform_rom_file(smd.c_str(), openrom::to_utf8(dir.path).c_str(),
                                         "smd-to-md", decoded, sizeof(decoded)));
  CHECK(read_bytes(decoded) == raw);

  std::vector<uint8_t> z64{0x80, 0x37, 0x12, 0x40, 1, 2, 3, 4};
  testutil::write_bytes(dir.path / "rom.z64", z64);
  char v64_path[OPENROM_PATH_MAX]{};
  const std::string z64_path = openrom::to_utf8(dir.path / "rom.z64");
  copy_result(openrom_transform_rom_file(z64_path.c_str(), openrom::to_utf8(dir.path).c_str(),
                                         "n64-to-v64", v64_path, sizeof(v64_path)));
  const std::vector<uint8_t> expected_v64{0x37, 0x80, 0x40, 0x12,
                                          2, 1, 4, 3};
  CHECK(read_bytes(v64_path) == expected_v64);
}

TEST_CASE("Phase 2 C ABI starts and stops a watch-folder worker") {
  testutil::TempDir dir("openrom_phase2_watch");
  {
    std::lock_guard<std::mutex> lock(watch_log_mutex);
    watch_log.clear();
  }
  OpenRomWatchHandle handle = 0;
  copy_result(openrom_watch_folder_start(
      openrom::to_utf8(dir.path / "in").c_str(),
      openrom::to_utf8(dir.path / "out").c_str(), "CHD", "Normal",
      0, 0, 1, 0, record_watch_log, nullptr, &handle));
  REQUIRE(handle != 0);
  for (int i = 0; i < 50 && !openrom_watch_folder_is_running(handle); ++i)
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  CHECK(openrom_watch_folder_is_running(handle) == 1);
  CHECK(openrom_watch_folder_stop(handle) == 1);
  for (int i = 0; i < 300 && openrom_watch_folder_is_running(handle); ++i)
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  CHECK(openrom_watch_folder_is_running(handle) == 0);
  CHECK(openrom_watch_folder_stop(handle) == 1);
  std::lock_guard<std::mutex> lock(watch_log_mutex);
  CHECK(watch_log.find("[WATCH]") != std::string::npos);
}
