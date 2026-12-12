#include "common.h"
#include "catch.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#include "hash.h"
#include "openrom.h"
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

TEST_CASE("v3 manifest parses actions and inline ui", "[plugin][v3]") {
  const std::string platform = openrom::current_platform_key();
  const auto raw = nlohmann::json::parse(R"({
    "schemaVersion": 3,
    "id": "v3-tool",
    "name": "V3 Tool",
    "version": "0.1.0",
    "minCoreVersion": "4.2.0",
    "publisher": {"id": "publisher", "name": "Publisher"},
    "actions": [
      {
        "id": "decrypt",
        "label": "Decrypt",
        "routes": [{"from": "3DS", "to": "3DS-Decrypted"}],
        "execution": {
          "kind": "process",
          "environments": {
            "PLATFORM": {"executable": "bin/decrypt", "sha256": "SHA"}
          },
          "args": [
            {"kind": "executable"},
            {"kind": "field", "field": "input"},
            {"kind": "field", "field": "outdir"}
          ],
          "successExitCodes": [0]
        }
      },
      {
        "id": "encrypt",
        "label": "Encrypt",
        "execution": {
          "kind": "process",
          "environments": {
            "PLATFORM": {"executable": "bin/encrypt", "sha256": "SHA"}
          },
          "args": [
            {"kind": "executable"},
            {"kind": "field", "field": "input"},
            {"kind": "field", "field": "outdir"}
          ]
        }
      }
    ],
    "ui": {
      "title": "V3 Tool",
      "tabs": [{
        "id": "main",
        "label": "Main",
        "sections": [{
          "elements": [
            {"type": "filePicker", "id": "input", "label": "Input", "required": true},
            {"type": "folderPicker", "id": "outdir", "label": "Output", "required": true},
            {"type": "button", "id": "run_decrypt", "label": "Decrypt", "action": "decrypt", "primary": true},
            {"type": "button", "id": "run_encrypt", "label": "Encrypt", "action": "encrypt"}
          ]
        }]
      }]
    }
  })");
  auto adjusted = raw;
  const std::string sha(64, 'a');
  for (auto& action : adjusted["actions"]) {
    action["execution"]["environments"][platform]["executable"] =
        action["id"] == "decrypt" ? "bin/decrypt" : "bin/encrypt";
    action["execution"]["environments"][platform]["sha256"] = sha;
    action["execution"]["environments"].erase("PLATFORM");
  }
  const auto manifest = openrom::PluginManifest::from_json(adjusted);
  REQUIRE(manifest.schema_version == 3);
  REQUIRE(manifest.actions.size() == 2);
  REQUIRE(manifest.ui.has_value());
  REQUIRE(manifest.ui->tabs.size() == 1);
  REQUIRE(manifest.find_action("decrypt") != nullptr);
  REQUIRE(manifest.validate().empty());
}

TEST_CASE("v3 ui sidecar loads and resolves field references", "[plugin][v3]") {
  TempDir dir("openrom_plugin_v3_ui");
  const std::string plugin_dir = openrom::to_utf8(dir.path / "sidecar");
  testutil::fs::create_directories(plugin_dir);
  const std::string platform = openrom::current_platform_key();
  nlohmann::json raw = {
      {"schemaVersion", 3},
      {"id", "sidecar"},
      {"name", "Sidecar"},
      {"version", "0.1.0"},
      {"publisher", {{"id", "publisher"}, {"name", "Publisher"}}},
      {"actions",
       nlohmann::json::array(
           {{{"id", "to-zar"},
             {"execution",
              {{"kind", "process"},
               {"environments",
                {{platform, {{"executable", "bin/tool"}, {"sha256", std::string(64, 'a')}}}}},
               {"args",
                nlohmann::json::array({{{"kind", "executable"}},
                                       {{"kind", "field"}, {"field", "input"}}})}}}}})},
      {"ui", "ui.json"}};
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  write_text(openrom::from_utf8(plugin_dir) / "ui.json", R"({
    "title": "Sidecar",
    "tabs": [{"id": "main", "label": "Main", "sections": [{"elements": [
      {"type": "filePicker", "id": "input", "label": "Input", "required": true},
      {"type": "button", "id": "run", "label": "Run", "action": "to-zar"}
    ]}]}]
  })");
  auto manifest = openrom::PluginManifest::from_json(raw);
  std::string error;
  REQUIRE(manifest.load_ui_from_directory(plugin_dir, error));
  REQUIRE(error.empty());
  REQUIRE(manifest.ui.has_value());
  REQUIRE(manifest.validate().empty());

  auto bad = raw;
  bad["actions"][0]["execution"]["args"][1]["field"] = "missing";
  auto bad_manifest = openrom::PluginManifest::from_json(bad);
  REQUIRE(bad_manifest.load_ui_from_directory(plugin_dir, error));
  const auto errors = bad_manifest.validate();
  bool found = false;
  for (const auto& item : errors) {
    if (item.find("unknown UI field") != std::string::npos) found = true;
  }
  REQUIRE(found);
}

#ifndef _WIN32
TEST_CASE("v3 process action binds field and fieldList values", "[plugin][v3]") {
  TempDir dir("openrom_plugin_v3_fields");
  const std::string plugin_dir = openrom::to_utf8(dir.path / "fields");
  testutil::fs::create_directories(plugin_dir);
  const auto binary = openrom::from_utf8(plugin_dir) / "bin" / "tool";
  testutil::fs::create_directories(binary.parent_path());
  const std::string script = "#!/bin/sh\nfor arg in \"$@\"; do printf '%s\\n' \"$arg\"; done\n";
  testutil::write_text(binary, script);
  testutil::fs::permissions(binary, testutil::fs::perms::owner_all |
                                        testutil::fs::perms::group_read |
                                        testutil::fs::perms::group_exec |
                                        testutil::fs::perms::others_read |
                                        testutil::fs::perms::others_exec);
  const std::string platform = openrom::current_platform_key();
  nlohmann::json raw = {
      {"schemaVersion", 3},
      {"id", "fields"},
      {"name", "Fields"},
      {"version", "0.1.0"},
      {"publisher", {{"id", "publisher"}, {"name", "Publisher"}}},
      {"actions",
       nlohmann::json::array(
           {{{"id", "run"},
             {"execution",
              {{"kind", "process"},
               {"environments",
                {{platform,
                  {{"executable", "bin/tool"},
                   {"sha256", sha256_hex(std::vector<uint8_t>(script.begin(), script.end()))}}}}},
               {"args",
                nlohmann::json::array({{{"kind", "executable"}},
                                       {{"kind", "field"}, {"field", "input"}},
                                       {{"kind", "fieldList"}, {"field", "files"}},
                                       {{"kind", "field"}, {"field", "verbosity"}}})}}}}})},
      {"ui",
       {{"tabs",
         nlohmann::json::array(
             {{{"id", "main"},
               {"label", "Main"},
               {"sections",
                nlohmann::json::array(
                    {{{"elements",
                       nlohmann::json::array(
                           {{{"type", "filePicker"}, {"id", "input"}, {"label", "Input"}},
                            {{"type", "filePicker"}, {"id", "files"}, {"label", "Files"}, {"multiple", true}},
                            {{"type", "dropdown"},
                             {"id", "verbosity"},
                             {"label", "Logging"},
                             {"options", nlohmann::json::array({{{"value", "--verbose"}, {"label", "Verbose"}}})}},
                            {{"type", "button"}, {"id", "run_button"}, {"label", "Run"}, {"action", "run"}}})}}})}}})}}}};
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  const auto manifest = openrom::PluginManifest::from_json(raw);
  REQUIRE(manifest.validate().empty());

  openrom::PluginExecutor executor(openrom::to_utf8(dir.path));
  std::string logged;
  const auto result = executor.run_action(
      manifest, "run",
      {{"input", {"/tmp/a.iso"}},
       {"files", {"/tmp/b.iso", "/tmp/c.iso"}},
       {"verbosity", {"--verbose"}}},
      "", [&](const std::string& line) { logged += line + "\n"; });
  REQUIRE(result.success);
  REQUIRE(logged.find("/tmp/a.iso") != std::string::npos);
  REQUIRE(logged.find("/tmp/b.iso") != std::string::npos);
  REQUIRE(logged.find("/tmp/c.iso") != std::string::npos);
  REQUIRE(logged.find("--verbose") != std::string::npos);
}
#endif

TEST_CASE("v3 python action runs through the embedded runtime", "[plugin][v3]") {
#ifdef _WIN32
  SUCCEED("Python action execution is exercised on POSIX runners");
#else
  if (std::system("python3 --version >/dev/null 2>&1") != 0) {
    SUCCEED("python3 is not available on this runner");
    return;
  }
  TempDir dir("openrom_plugin_v3_python");
  const std::string plugin_dir = openrom::to_utf8(dir.path / "python");
  testutil::fs::create_directories(openrom::from_utf8(plugin_dir) / "scripts");
  testutil::write_text(openrom::from_utf8(plugin_dir) / "scripts" / "verify.py",
                       "import pathlib, sys\npathlib.Path(sys.argv[1]).write_text('|'.join(sys.argv[2:]))\n");
  nlohmann::json raw = {
      {"schemaVersion", 3},
      {"id", "python"},
      {"name", "Python Tool"},
      {"version", "0.1.0"},
      {"publisher", {{"id", "publisher"}, {"name", "Publisher"}}},
      {"actions",
       nlohmann::json::array(
           {{{"id", "verify"},
             {"execution",
              {{"kind", "python"},
               {"runtime", {{"name", "python"}, {"version", ">=3.11"}}},
               {"entrypoint", "scripts/verify.py"},
               {"args", nlohmann::json::array({{{"kind", "field"}, {"field", "report"}},
                                               {{"kind", "literal"}, {"value", "--input"}},
                                               {{"kind", "field"}, {"field", "input"}}})}}}}})},
      {"ui",
       {{"tabs",
         nlohmann::json::array(
             {{{"id", "main"},
               {"label", "Main"},
               {"sections",
                nlohmann::json::array(
                    {{{"elements",
                       nlohmann::json::array(
                           {{{"type", "filePicker"}, {"id", "input"}, {"label", "Input"}},
                            {{"type", "filePicker"}, {"id", "report"}, {"label", "Report"}, {"mode", "save"}}})}}})}}})}}}};
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  const auto manifest = openrom::PluginManifest::from_json(raw);
  REQUIRE(manifest.validate().empty());

  const std::string report = openrom::to_utf8(dir.path / "report.txt");
  openrom::PluginExecutor executor(openrom::to_utf8(dir.path));
  openrom::PluginFieldValues fields = {{"report", {report}},
                                       {"input", {"/tmp/source.nkit.iso"}}};
  const auto result = executor.run_action(manifest, "verify", fields, "");
  INFO(result.error);
  REQUIRE(result.success);
  REQUIRE(testutil::read_text(openrom::from_utf8(report)) ==
          "--input|/tmp/source.nkit.iso");
#endif
}

TEST_CASE("v3 wasm manifests validate and report unsupported execution",
          "[plugin][v3]") {
  const auto raw = nlohmann::json::parse(R"({
    "schemaVersion": 3,
    "id": "crc32-check",
    "name": "CRC32 Check",
    "version": "0.1.0",
    "publisher": {"id": "publisher", "name": "Publisher"},
    "execution": {
      "kind": "wasm",
      "module": "plugin.wasm",
      "imports": ["env.read_chunk"],
      "args": [{"kind": "input"}, {"kind": "output"}],
      "permissions": ["fs.read:input", "fs.write:output"],
      "limits": {"wallClockSeconds": 120, "memoryMb": 256}
    }
  })");
  const auto manifest = openrom::PluginManifest::from_json(raw);
  REQUIRE(manifest.validate().empty());
  TempDir dir("openrom_plugin_v3_wasm");
  const std::string plugin_dir = openrom::to_utf8(dir.path / "crc32-check");
  testutil::fs::create_directories(plugin_dir);
  testutil::write_text(openrom::from_utf8(plugin_dir) / "plugin.wasm", "wasm");
  testutil::write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  openrom::PluginExecutor executor(openrom::to_utf8(dir.path));
  openrom::RegisteredConversion conversion;
  conversion.plugin_id = manifest.id;
  conversion.manifest = manifest;
  const auto result = executor.run(conversion, "", "", "", "", nullptr, nullptr);
  REQUIRE_FALSE(result.success);
  REQUIRE(result.error.find("WebAssembly") != std::string::npos);
}

TEST_CASE("v3 javascript action runs through Node", "[plugin][v3]") {
#ifdef _WIN32
  SUCCEED("JavaScript action execution is exercised on POSIX runners");
#else
  if (std::system("node --version >/dev/null 2>&1") != 0) {
    SUCCEED("node is not available on this runner");
    return;
  }
  TempDir dir("openrom_plugin_v3_node");
  const std::string plugin_dir = openrom::to_utf8(dir.path / "node");
  testutil::fs::create_directories(openrom::from_utf8(plugin_dir) / "scripts");
  testutil::write_text(
      openrom::from_utf8(plugin_dir) / "scripts" / "verify.js",
      "const fs = require('fs');\n"
      "fs.writeFileSync(process.argv[2], process.argv.slice(3).join('|'));\n");
  nlohmann::json raw = {
      {"schemaVersion", 3},
      {"id", "node"},
      {"name", "Node Tool"},
      {"version", "0.1.0"},
      {"publisher", {{"id", "publisher"}, {"name", "Publisher"}}},
      {"actions",
       nlohmann::json::array(
           {{{"id", "verify"},
             {"execution",
              {{"kind", "javascript"},
               {"runtime", {{"name", "node"}, {"version", ">=20"}}},
               {"entrypoint", "scripts/verify.js"},
               {"args", nlohmann::json::array({{{"kind", "field"}, {"field", "report"}},
                                               {{"kind", "literal"}, {"value", "--input"}},
                                               {{"kind", "field"}, {"field", "input"}}})}}}}})},
      {"ui",
       {{"tabs",
         nlohmann::json::array(
             {{{"id", "main"},
               {"label", "Main"},
               {"sections",
                nlohmann::json::array(
                    {{{"elements",
                       nlohmann::json::array(
                           {{{"type", "filePicker"}, {"id", "input"}, {"label", "Input"}},
                            {{"type", "filePicker"}, {"id", "report"}, {"label", "Report"}, {"mode", "save"}}})}}})}}})}}}};
  write_text(openrom::from_utf8(plugin_dir) / "plugin.json", raw.dump());
  const auto manifest = openrom::PluginManifest::from_json(raw);
  REQUIRE(manifest.validate().empty());

  const std::string report = openrom::to_utf8(dir.path / "report.txt");
  openrom::PluginExecutor executor(openrom::to_utf8(dir.path));
  openrom::PluginFieldValues fields = {{"report", {report}},
                                       {"input", {"/tmp/source.iso"}}};
  const auto result = executor.run_action(manifest, "verify", fields, "");
  INFO(result.error);
  REQUIRE(result.success);
  REQUIRE(testutil::read_text(openrom::from_utf8(report)) ==
          "--input|/tmp/source.iso");
#endif
}

TEST_CASE("C ABI semver compare and compatibility mirror the core rules",
          "[plugin][capi]") {
  REQUIRE(openrom_semver_compare("1.2.3", "1.2.4") == -1);
  REQUIRE(openrom_semver_compare("1.2.4", "1.2.3") == 1);
  REQUIRE(openrom_semver_compare("1.2.3", "1.2.3") == 0);
  // Loose parsing: a leading "v" and a truncated "3.9" are accepted.
  REQUIRE(openrom_semver_compare("v1.2.3", "1.2.3") == 0);
  REQUIRE(openrom_semver_compare("3.9", "3.9.0") == 0);
  // Pre-release sorts below the release.
  REQUIRE(openrom_semver_compare("1.0.0-rc.1", "1.0.0") == -1);
  REQUIRE(openrom_semver_compare("not-a-version", "1.0.0") ==
          OPENROM_SEMVER_INVALID);

  REQUIRE(openrom_plugin_is_compatible("4.3.1", "3.9.0") == 1);
  REQUIRE(openrom_plugin_is_compatible("4.3.1", "4.3.1") == 1);
  REQUIRE(openrom_plugin_is_compatible("4.3.1", "4.3.2") == 0);
  // An absent minimum imposes no constraint.
  REQUIRE(openrom_plugin_is_compatible("4.3.1", "") == 1);
  REQUIRE(openrom_plugin_is_compatible("4.3.1", nullptr) == 1);
  // An unparseable minimum is treated as incompatible, matching the list filter.
  REQUIRE(openrom_plugin_is_compatible("4.3.1", "soon") == 0);
}
