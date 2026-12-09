#include "common.h"
#include "catch.hpp"

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "hash.h"
#include "plugin.h"
#include "test_util.h"
#include "zip.h"

namespace {

using testutil::TempDir;
using testutil::write_text;

std::string sha256_hex(const std::vector<uint8_t>& data) {
  openrom::Sha256 sha;
  sha.update(data.data(), data.size());
  const auto digest = sha.final();
  static const char* digits = "0123456789abcdef";
  std::string out;
  for (uint8_t byte : digest) {
    out.push_back(digits[byte >> 4]);
    out.push_back(digits[byte & 0x0F]);
  }
  return out;
}

std::string binary_rel() {
  const std::string platform = openrom::current_platform_key();
  if (platform == "windows_x64") return "bin/windows/x86_64/tool.exe";
  if (platform == "windows_arm64") return "bin/windows/arm64/tool.exe";
  if (platform == "macos_arm64") return "bin/macos/arm64/tool";
  if (platform == "macos_x64") return "bin/macos/x86_64/tool";
  if (platform == "linux_arm64") return "bin/linux/arm64/tool";
  return "bin/linux/x86_64/tool";
}

std::string manifest_json(const std::string& id = "test-plugin",
                          const std::string& version = "1.0.0",
                          const std::string& min_core = "3.0.0",
                          bool override = false) {
  const std::string executable = binary_rel();
  const std::string sha = sha256_hex({1, 2, 3});
  return std::string(R"({
    "schemaVersion": 2,
    "id": ")") + id + R"(",
    "name": "Test Plugin",
    "version": ")" + version + R"(",
    "minCoreVersion": ")" + min_core + R"(",
    "publisher": {"id": "publisher", "name": "Publisher"},
    "description": "Test",
    "routes": [{"from": "ISO", "to": "CUE", "override": )" +
         (override ? "true" : "false") + R"(}],
    "execution": {
      "kind": "process",
      "environments": {
        ")" + openrom::current_platform_key() + R"(": {
          "executable": ")" + executable + R"(",
          "sha256": ")" + sha + R"("
        }
      },
      "args": [
        {"kind": "executable"},
        {"kind": "literal", "value": "convert"},
        {"kind": "input"},
        {"kind": "output"}
      ],
      "successExitCodes": [0]
    },
    "extensions": [
      {"ext": ".iso", "format": "ISO", "platform": "Disc", "color": "#123456"}
    ]
  })";
}

void write_plugin(const std::string& dir, const std::string& manifest,
                  const std::vector<uint8_t>& binary) {
  testutil::fs::create_directories(dir);
  write_text(openrom::from_utf8(dir) / "plugin.json", manifest);
  const auto rel = openrom::from_utf8(dir) / openrom::from_utf8(binary_rel());
  testutil::fs::create_directories(rel.parent_path());
  testutil::write_bytes(rel, binary);
}

std::vector<uint8_t> make_archive(const std::string& dir,
                                  const std::string& archive) {
  std::vector<openrom::ZipEntry> entries;
  for (const auto& item :
       testutil::fs::recursive_directory_iterator(openrom::from_utf8(dir))) {
    if (!item.is_regular_file()) continue;
    openrom::ZipEntry entry;
    entry.name = openrom::to_utf8(
        testutil::fs::relative(item.path(), openrom::from_utf8(dir)));
    std::replace(entry.name.begin(), entry.name.end(), '\\', '/');
    entry.data = testutil::read_bytes(item.path());
    entries.push_back(std::move(entry));
  }
  std::string error;
  REQUIRE(openrom::zip_create(archive, entries, error));
  return testutil::read_bytes(openrom::from_utf8(archive));
}

}  // namespace

TEST_CASE("SemVer parses, orders and handles pre-release", "[plugin]") {
  using openrom::SemVer;
  REQUIRE(SemVer::try_parse("1.2.3").has_value());
  REQUIRE(SemVer::try_parse("v1.2").has_value() == false);
  REQUIRE(SemVer::try_parse_loose("v1.2").value().to_string() == "1.2.0");
  REQUIRE(SemVer::try_parse("1.0.0-alpha").value() <
          SemVer::try_parse("1.0.0").value());
  REQUIRE(SemVer::try_parse("1.0.0-alpha.1").value() <
          SemVer::try_parse("1.0.0-alpha.2").value());
  REQUIRE(SemVer::try_parse("1.0.0+build").value() ==
          SemVer::try_parse("1.0.0").value());
  REQUIRE(SemVer::try_parse("01.0.0").has_value() == false);
}

TEST_CASE("plugin manifest parses routes, extensions and validates",
          "[plugin]") {
  const auto manifest =
      openrom::PluginManifest::from_json(nlohmann::json::parse(manifest_json()));
  REQUIRE(manifest.id == "test-plugin");
  REQUIRE(manifest.schema_version == 2);
  REQUIRE(manifest.routes.size() == 1);
  REQUIRE(manifest.routes[0].from == "ISO");
  REQUIRE(manifest.extensions.size() == 1);
  REQUIRE(manifest.supports_host_platform());
  REQUIRE(manifest.validate().empty());

  auto bad = nlohmann::json::parse(manifest_json());
  bad["id"] = "Bad Id!";
  REQUIRE_FALSE(openrom::PluginManifest::from_json(bad).validate().empty());
}

TEST_CASE("plugin manifest rejects unsafe executable paths", "[plugin]") {
  auto raw = nlohmann::json::parse(manifest_json());
  raw["execution"]["environments"][openrom::current_platform_key()]
     ["executable"] = "../../evil";
  const auto manifest = openrom::PluginManifest::from_json(raw);
  const auto errors = manifest.validate();
  REQUIRE(errors.size() >= 1);
  bool found = false;
  for (const auto& error : errors) {
    if (error.find("relative path") != std::string::npos) found = true;
  }
  REQUIRE(found);
}

TEST_CASE("legacy v1 manifest converts command tokens", "[plugin]") {
  const auto raw = nlohmann::json::parse(R"({
    "id": "legacy", "name": "Legacy", "version": "1.0.0", "author": "Someone",
    "binaries": {"linux_x64": {"executable": "bin/linux/x86_64/tool"}},
    "conversions": [{"from": "ISO", "to": "CUE", "command": "{bin} --in {in} --out {out}"}]
  })");
  const auto manifest = openrom::PluginManifest::from_json(raw);
  REQUIRE(manifest.schema_version == 1);
  REQUIRE(manifest.routes.size() == 1);
  REQUIRE(manifest.execution.args.size() == 5);
  REQUIRE(manifest.execution.args[0].kind == openrom::PluginArgKind::Executable);
  REQUIRE(manifest.execution.args[2].kind == openrom::PluginArgKind::Input);
}

TEST_CASE("plugin registry registers routes and honours overrides", "[plugin]") {
  auto& registry = openrom::PluginRegistry::instance();
  registry.clear();
  const auto manifest =
      openrom::PluginManifest::from_json(nlohmann::json::parse(manifest_json(
          "test-plugin", "1.0.0", "3.0.0", true)));
  registry.register_plugin(manifest);
  REQUIRE(registry.active_plugins().size() == 1);
  REQUIRE(registry.supported_input().count(".iso") == 1);
  REQUIRE(registry.get_conversion("iso", "cue") != nullptr);
  REQUIRE(registry.has_override("ISO", "CUE"));
  REQUIRE(registry.resolve_route("ISO", "CUE", {"ISO->CUE"}) != nullptr);
  registry.unregister_plugin("test-plugin");
  REQUIRE(registry.active_plugins().empty());
}

TEST_CASE("plugin installer installs, verifies and rejects bad archives",
          "[plugin]") {
  TempDir dir("openrom_plugin_install");
  const auto source = openrom::to_utf8(dir.path / "source");
  write_plugin(source, manifest_json(), {1, 2, 3});
  const auto archive = openrom::to_utf8(dir.path / "plugin.orplug");
  const auto bytes = make_archive(source, archive);
  const auto archive_sha = sha256_hex(bytes);

  const auto plugins = openrom::to_utf8(dir.path / "plugins");
  openrom::PluginInstaller installer(plugins, openrom::SemVer{3, 9, 0});
  auto result = installer.install_from_archive(archive, archive_sha);
  REQUIRE(result.success);
  REQUIRE(testutil::fs::exists(openrom::from_utf8(plugins) / "test-plugin" /
                               "plugin.json"));
  REQUIRE(testutil::fs::exists(openrom::from_utf8(plugins) / "test-plugin" /
                               openrom::from_utf8(binary_rel())));

  auto mismatch = installer.install_from_archive(
      archive, std::string(64, '0'));
  REQUIRE_FALSE(mismatch.success);
  REQUIRE(mismatch.error.find("checksum mismatch") != std::string::npos);
}

TEST_CASE("plugin installer enforces min core version", "[plugin]") {
  TempDir dir("openrom_plugin_core");
  const auto source = openrom::to_utf8(dir.path / "source");
  write_plugin(source, manifest_json("future", "1.0.0", "99.0.0"), {1, 2, 3});
  const auto archive = openrom::to_utf8(dir.path / "future.orplug");
  make_archive(source, archive);
  openrom::PluginInstaller installer(openrom::to_utf8(dir.path / "plugins"),
                                     openrom::SemVer{3, 9, 0});
  auto result = installer.install_from_archive(archive);
  REQUIRE_FALSE(result.success);
  REQUIRE(result.error.find("requires OpenROM core") != std::string::npos);
}

TEST_CASE("plugin installer rejects SHA mismatch", "[plugin]") {
  TempDir dir("openrom_plugin_sha");
  auto raw = nlohmann::json::parse(manifest_json());
  raw["execution"]["environments"][openrom::current_platform_key()]["sha256"] =
      std::string(64, 'a');
  const auto source = openrom::to_utf8(dir.path / "source");
  write_plugin(source, raw.dump(), {1, 2, 3});
  const auto archive = openrom::to_utf8(dir.path / "bad.orplug");
  make_archive(source, archive);
  openrom::PluginInstaller installer(openrom::to_utf8(dir.path / "plugins"),
                                     openrom::SemVer{3, 9, 0});
  auto result = installer.install_from_archive(archive);
  REQUIRE_FALSE(result.success);
  REQUIRE(result.error.find("SHA-256 mismatch") != std::string::npos);
}

#ifndef _WIN32
TEST_CASE("plugin executor passes paths as argv without a shell", "[plugin]") {
  TempDir dir("openrom_plugin_exec");
  const auto plugin_dir = openrom::to_utf8(dir.path / "plugins" / "exec");
  testutil::fs::create_directories(plugin_dir);
  const auto binary = openrom::from_utf8(plugin_dir) /
                      openrom::from_utf8(binary_rel());
  testutil::fs::create_directories(binary.parent_path());
  const std::string script = "#!/bin/sh\nprintf '%s\\n' \"$1\"\n";
  testutil::write_text(binary, script);
  testutil::fs::permissions(binary, testutil::fs::perms::owner_all |
                                        testutil::fs::perms::group_read |
                                        testutil::fs::perms::group_exec |
                                        testutil::fs::perms::others_read |
                                        testutil::fs::perms::others_exec);
  auto raw = nlohmann::json::parse(manifest_json("exec"));
  raw["execution"]["environments"][openrom::current_platform_key()]["sha256"] =
      sha256_hex(std::vector<uint8_t>(script.begin(), script.end()));
  raw["execution"]["args"] = nlohmann::json::array(
      {{{"kind", "executable"}}, {{"kind", "input"}}});
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  const auto manifest = openrom::PluginManifest::from_json(raw);
  openrom::RegisteredConversion conversion;
  conversion.plugin_id = manifest.id;
  conversion.from = "ISO";
  conversion.to = "CUE";
  conversion.manifest = manifest;
  conversion.executable_rel_path = binary_rel();

  openrom::PluginExecutor executor(openrom::to_utf8(dir.path / "plugins"));
  std::string logged;
  const auto result = executor.run(
      conversion, "/tmp/rom;$(touch hacked).iso", "/tmp/out.cue", "/tmp", "",
      [&](const std::string& line) { logged += line + "\n"; });
  REQUIRE(result.success);
  REQUIRE(logged.find("/tmp/rom;$(touch hacked).iso") != std::string::npos);
  REQUIRE_FALSE(testutil::fs::exists("/tmp/hacked"));
}
TEST_CASE("plugin executor enforces the manifest timeout", "[plugin]") {
  TempDir dir("openrom_plugin_timeout");
  const auto plugin_dir = openrom::to_utf8(dir.path / "plugins" / "slow");
  testutil::fs::create_directories(plugin_dir);
  const auto binary = openrom::from_utf8(plugin_dir) /
                      openrom::from_utf8(binary_rel());
  testutil::fs::create_directories(binary.parent_path());
  const std::string script = "#!/bin/sh\nsleep 10\n";
  testutil::write_text(binary, script);
  testutil::fs::permissions(binary, testutil::fs::perms::owner_all |
                                        testutil::fs::perms::group_read |
                                        testutil::fs::perms::group_exec |
                                        testutil::fs::perms::others_read |
                                        testutil::fs::perms::others_exec);
  auto raw = nlohmann::json::parse(manifest_json("slow"));
  raw["execution"]["environments"][openrom::current_platform_key()]["sha256"] =
      sha256_hex(std::vector<uint8_t>(script.begin(), script.end()));
  raw["execution"]["args"] =
      nlohmann::json::array({nlohmann::json{{"kind", "executable"}}});
  raw["execution"]["timeoutSeconds"] = 1;
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  const auto manifest = openrom::PluginManifest::from_json(raw);
  REQUIRE(manifest.execution.timeout_seconds == 1);
  REQUIRE(manifest.execution.args.size() == 1);
  openrom::RegisteredConversion conversion;
  conversion.plugin_id = manifest.id;
  conversion.from = "ISO";
  conversion.to = "CUE";
  conversion.manifest = manifest;
  conversion.executable_rel_path = binary_rel();
  openrom::PluginExecutor executor(openrom::to_utf8(dir.path / "plugins"));
  const auto result = executor.run(conversion, "/tmp/in.iso", "/tmp/out.cue",
                                   "/tmp", "", nullptr, nullptr);
  REQUIRE_FALSE(result.success);
  REQUIRE(result.error.find("timed out") != std::string::npos);
}
#endif

TEST_CASE("plugin builder scaffolds, packs and validates an archive",
          "[plugin]") {
  TempDir dir("openrom_plugin_build");
  const auto plugin_dir = openrom::to_utf8(dir.path / "my-plugin");
  openrom::OrplugBuilder builder(openrom::SemVer{3, 9, 0});
  auto init = builder.init(plugin_dir, "My Plugin", "my-plugin");
  REQUIRE(init.success);
  REQUIRE(testutil::fs::exists(openrom::from_utf8(plugin_dir) / "plugin.json"));
  REQUIRE(testutil::fs::exists(openrom::from_utf8(plugin_dir) / "bin" /
                               "linux" / "x86_64"));

  for (const auto& rel : {"bin/windows/x86_64/my-plugin.exe",
                          "bin/linux/x86_64/my-plugin",
                          "bin/macos/arm64/my-plugin"}) {
    const auto path = openrom::from_utf8(plugin_dir) / rel;
    testutil::fs::create_directories(path.parent_path());
    testutil::write_text(path, "binary");
  }
  auto packed = builder.pack(plugin_dir);
  REQUIRE(packed.success);
  REQUIRE(testutil::fs::exists(packed.output_path));
  REQUIRE(packed.archive_sha256.size() == 64);
  REQUIRE(packed.marketplace_entry.has_value());
  REQUIRE((*packed.marketplace_entry)["publisherId"] == "your-publisher-id");

  const auto validation = builder.validate(packed.output_path);
  REQUIRE(validation.success);
  REQUIRE(validation.manifest.has_value());
  REQUIRE(validation.manifest->execution.environments.size() == 3);
  REQUIRE(validation.manifest->execution.environments.at("linux_x64").sha256.size() == 64);
}

TEST_CASE("plugin builder rejects invalid SemVer", "[plugin]") {
  TempDir dir("openrom_plugin_badver");
  const auto plugin_dir = openrom::to_utf8(dir.path / "bad");
  openrom::OrplugBuilder builder(openrom::SemVer{3, 9, 0});
  REQUIRE(builder.init(plugin_dir, "Bad", "bad").success);
  auto manifest = nlohmann::json::parse(
      testutil::read_text(openrom::from_utf8(plugin_dir) / "plugin.json"));
  manifest["version"] = "not-a-semver";
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", manifest.dump());
  const auto packed = builder.pack(plugin_dir);
  REQUIRE_FALSE(packed.success);
  REQUIRE(packed.error.find("SemVer") != std::string::npos);
}

TEST_CASE("platform_key_from_executable maps layout", "[plugin]") {
  REQUIRE(openrom::platform_key_from_executable("bin/linux/x86_64/tool").value() ==
          "linux_x64");
  REQUIRE(openrom::platform_key_from_executable("bin/macos/arm64/tool").value() ==
          "macos_arm64");
  REQUIRE(openrom::platform_key_from_executable("bin/windows/amd64/tool.exe").value() ==
          "windows_x64");
  REQUIRE_FALSE(openrom::platform_key_from_executable("tool").has_value());
}
