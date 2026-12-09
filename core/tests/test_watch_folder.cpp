#include "common.h"
#include "catch.hpp"

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "test_util.h"
#include "watch_folder.h"

namespace {

using testutil::TempDir;

class ScriptedProbe {
 public:
  explicit ScriptedProbe(std::vector<std::optional<int64_t>> sizes)
      : sizes_(std::move(sizes)) {}
  std::optional<int64_t> operator()(const std::string&) {
    const auto value = sizes_[std::min(index_, sizes_.size() - 1)];
    ++index_;
    return value;
  }
  int calls() const { return index_; }

 private:
  std::vector<std::optional<int64_t>> sizes_;
  size_t index_ = 0;
};

std::unique_ptr<openrom::WatchFolderDaemon> build(
    const testutil::fs::path& root, ScriptedProbe& probe,
    std::vector<openrom::ConversionJob>* jobs, bool result = true) {
  openrom::WatchFolderOptions options;
  options.input_dir = openrom::to_utf8(root / "in");
  options.output_dir = openrom::to_utf8(root / "out");
  options.settle_seconds = 2;
  options.poll_interval_ms = 500;
  auto daemon = std::make_unique<openrom::WatchFolderDaemon>(
      options, [jobs, result](openrom::ConversionJob& job) {
        jobs->push_back(job);
        job.status = result ? "Done" : "Failed";
        return result;
      });
  daemon->set_size_probe(
      [&probe](const std::string& path) { return probe(path); });
  daemon->set_sleeper([](int) {});
  return daemon;
}

}  // namespace

TEST_CASE("watch folder debounce settles only after a stable window",
          "[watch]") {
  TempDir dir("openrom_watch_stable");
  ScriptedProbe probe({100, 100, 100, 100, 100});
  std::vector<openrom::ConversionJob> jobs;
  auto daemon = build(dir.path, probe, &jobs);
  REQUIRE(daemon->await_stable("/x/rom.iso").value() == 100);

  ScriptedProbe growing({10, 20, 30, 40, 50, 50, 50, 50, 50});
  std::vector<openrom::ConversionJob> ignored;
  auto second = build(dir.path, growing, &ignored);
  REQUIRE(second->await_stable("/x/rom.iso").value() == 50);
  REQUIRE(growing.calls() > 4);

  ScriptedProbe vanished({100, std::nullopt});
  auto third = build(dir.path, vanished, &ignored);
  REQUIRE_FALSE(third->await_stable("/x/rom.iso").has_value());
}

TEST_CASE("watch folder converts supported files once", "[watch]") {
  TempDir dir("openrom_watch_convert");
  testutil::fs::create_directories(dir.path / "in");
  testutil::fs::create_directories(dir.path / "out");
  const auto rom = dir.path / "in" / "game.iso";
  testutil::write_bytes(rom, std::vector<uint8_t>(16, 0));
  ScriptedProbe probe({16, 16, 16, 16, 16});
  std::vector<openrom::ConversionJob> jobs;
  auto daemon = build(dir.path, probe, &jobs);

  REQUIRE(daemon->handle_file(openrom::to_utf8(rom)));
  REQUIRE(jobs.size() == 1);
  REQUIRE(jobs[0].filepath == openrom::to_utf8(rom));
  REQUIRE(jobs[0].output_dir == openrom::to_utf8(dir.path / "out"));
  REQUIRE(jobs[0].target_format == "CHD");
  REQUIRE_FALSE(daemon->handle_file(openrom::to_utf8(rom)));
  REQUIRE(jobs.size() == 1);
}

TEST_CASE("watch folder skips unsupported and output files", "[watch]") {
  TempDir dir("openrom_watch_skip");
  testutil::fs::create_directories(dir.path / "in");
  testutil::fs::create_directories(dir.path / "out");
  const auto text = dir.path / "in" / "notes.txt";
  testutil::write_text(text, "nope");
  const auto produced = dir.path / "out" / "game.chd";
  testutil::write_bytes(produced, std::vector<uint8_t>(8, 0));
  ScriptedProbe probe({8, 8, 8, 8, 8});
  std::vector<openrom::ConversionJob> jobs;
  auto daemon = build(dir.path, probe, &jobs);
  REQUIRE_FALSE(daemon->handle_file(openrom::to_utf8(text)));
  REQUIRE_FALSE(daemon->handle_file(openrom::to_utf8(produced)));
  REQUIRE(jobs.empty());
}

TEST_CASE("watch folder deletes source only after success", "[watch]") {
  TempDir dir("openrom_watch_delete");
  testutil::fs::create_directories(dir.path / "in");
  testutil::fs::create_directories(dir.path / "out");
  const auto rom = dir.path / "in" / "game.iso";
  testutil::write_bytes(rom, std::vector<uint8_t>(16, 0));

  ScriptedProbe ok_probe({16, 16, 16, 16, 16});
  std::vector<openrom::ConversionJob> jobs;
  openrom::WatchFolderOptions options;
  options.input_dir = openrom::to_utf8(dir.path / "in");
  options.output_dir = openrom::to_utf8(dir.path / "out");
  options.settle_seconds = 2;
  options.poll_interval_ms = 500;
  options.delete_source = true;
  openrom::WatchFolderDaemon success(
      options, [&jobs](openrom::ConversionJob& job) {
        jobs.push_back(job);
        return true;
      });
  success.set_size_probe([&ok_probe](const std::string& p) { return ok_probe(p); });
  success.set_sleeper([](int) {});
  REQUIRE(success.handle_file(openrom::to_utf8(rom)));
  REQUIRE_FALSE(testutil::fs::exists(rom));

  const auto failing = dir.path / "in" / "bad.iso";
  testutil::write_bytes(failing, std::vector<uint8_t>(16, 0));
  ScriptedProbe fail_probe({16, 16, 16, 16, 16});
  openrom::WatchFolderDaemon failure(
      options, [](openrom::ConversionJob&) { return false; });
  failure.set_size_probe([&fail_probe](const std::string& p) { return fail_probe(p); });
  failure.set_sleeper([](int) {});
  REQUIRE_FALSE(failure.handle_file(openrom::to_utf8(failing)));
  REQUIRE(testutil::fs::exists(failing));
}

TEST_CASE("watch folder sweep processes existing files", "[watch]") {
  TempDir dir("openrom_watch_sweep");
  testutil::fs::create_directories(dir.path / "in");
  testutil::fs::create_directories(dir.path / "out");
  testutil::write_bytes(dir.path / "in" / "a.iso", std::vector<uint8_t>(16, 0));
  testutil::write_bytes(dir.path / "in" / "b.iso", std::vector<uint8_t>(16, 0));
  testutil::write_text(dir.path / "in" / "readme.txt", "nope");
  ScriptedProbe probe({16, 16, 16, 16, 16});
  std::vector<openrom::ConversionJob> jobs;
  auto daemon = build(dir.path, probe, &jobs);
  daemon->sweep_existing();
  REQUIRE(jobs.size() == 2);
}
