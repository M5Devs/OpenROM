#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "nlohmann/json.hpp"

namespace openrom {

struct SemVer {
  int major = 0;
  int minor = 0;
  int patch = 0;
  std::vector<std::string> pre_release;
  std::vector<std::string> build;

  static std::optional<SemVer> try_parse(const std::string& value);
  static std::optional<SemVer> try_parse_loose(const std::string& value);

  int compare(const SemVer& other) const;
  bool operator<(const SemVer& other) const { return compare(other) < 0; }
  bool operator>(const SemVer& other) const { return compare(other) > 0; }
  bool operator<=(const SemVer& other) const { return compare(other) <= 0; }
  bool operator>=(const SemVer& other) const { return compare(other) >= 0; }
  bool operator==(const SemVer& other) const { return compare(other) == 0; }
  bool operator!=(const SemVer& other) const { return !(*this == other); }
  bool is_pre_release() const { return !pre_release.empty(); }
  std::string to_string() const;
};

enum class PluginArgKind {
  Executable,
  Literal,
  Input,
  Output,
  OutputDir,
  Cue,
  InputName,
  OutputName,
  Field,
  FieldList,
};

std::string plugin_arg_kind_name(PluginArgKind kind);
std::optional<PluginArgKind> plugin_arg_kind_from_name(const std::string& name);

enum class PluginExecutionKind { Process, Python, Javascript, Wasm, Library };
std::string plugin_execution_kind_name(PluginExecutionKind kind);
std::optional<PluginExecutionKind> plugin_execution_kind_from_name(
    const std::string& name);

struct PluginArg {
  PluginArgKind kind = PluginArgKind::Literal;
  std::string value;
  std::string field;

  static PluginArg from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
  std::optional<std::string> resolve(
      const std::map<PluginArgKind, std::string>& values) const;
};

struct PluginEnvironment {
  std::string executable;
  std::string sha256;

  static PluginEnvironment from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginRuntime {
  std::string name;
  std::string version;

  static PluginRuntime from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginLimits {
  int wall_clock_seconds = 0;
  int cpu_seconds = 0;
  int memory_mb = 0;

  static PluginLimits from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginExecution {
  PluginExecutionKind kind = PluginExecutionKind::Process;
  std::map<std::string, PluginEnvironment> environments;
  PluginRuntime runtime;
  std::string entrypoint;
  std::string module;
  std::vector<std::string> imports;
  std::vector<std::string> permissions;
  PluginLimits limits;
  std::vector<PluginArg> args;
  std::vector<int> success_exit_codes{0};
  int timeout_seconds = 0;
  std::map<std::string, std::string> environment;

  static PluginExecution from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
  std::optional<PluginEnvironment> current_environment() const;
  bool supports_current_platform() const;
  bool is_script() const {
    return kind == PluginExecutionKind::Python ||
           kind == PluginExecutionKind::Javascript;
  }
};

struct PluginRoute {
  std::string from;
  std::string to;
  bool override = false;

  static PluginRoute from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
  std::string key() const { return from + "->" + to; }
};

struct PluginExtension {
  std::string ext;
  std::string format;
  std::string platform;
  std::string color = "#7a8a9a";

  static PluginExtension from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginPublisher {
  std::string id;
  std::string name;
  bool verified = false;

  static PluginPublisher legacy(const std::string& author);
  static PluginPublisher from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginUiOption {
  std::string value;
  std::string label;

  static PluginUiOption from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginUiElement {
  std::string type;
  std::string id;
  std::string label;
  std::string description;
  std::vector<std::string> extensions;
  bool multiple = false;
  std::string mode = "open";
  bool required = false;
  std::vector<PluginUiOption> options;
  std::string default_value;
  bool default_bool = false;
  std::string placeholder;
  std::string action;
  bool primary = false;
  std::string text;

  static PluginUiElement from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginUiSection {
  std::string title;
  std::string description;
  std::vector<PluginUiElement> elements;

  static PluginUiSection from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginUiTab {
  std::string id;
  std::string label;
  std::string description;
  std::vector<PluginUiSection> sections;

  static PluginUiTab from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginUi {
  std::string title;
  std::string description;
  std::vector<PluginUiTab> tabs;

  static PluginUi from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginAction {
  std::string id;
  std::string label;
  std::string description;
  std::vector<PluginRoute> routes;
  PluginExecution execution;

  static PluginAction from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
};

struct PluginManifest {
  int schema_version = 2;
  std::string id;
  std::string name;
  SemVer version;
  std::optional<SemVer> min_core_version;
  std::string description;
  PluginPublisher publisher;
  std::vector<PluginRoute> routes;
  bool has_execution = false;
  PluginExecution execution;
  std::vector<PluginAction> actions;
  std::optional<PluginUi> ui;
  std::string ui_file;
  std::string ui_error;
  std::vector<PluginExtension> extensions;
  std::string category;

  static PluginManifest from_json(const nlohmann::json& json);
  nlohmann::json to_json() const;
  std::vector<std::string> validate() const;
  bool load_ui_from_directory(const std::string& plugin_dir, std::string& error);
  bool load_ui_from_json(const nlohmann::json& json, std::string& error);
  const PluginAction* find_action(const std::string& action_id) const;
  std::vector<const PluginExecution*> executions() const;
  bool supports_host_platform() const;
};

std::string current_platform_key();

/// Returns `plugin.json`, or the `<id>.plugin.json` sidecar name, when either
/// exists in `dir`. Returns an empty path when neither is present.
std::filesystem::path find_plugin_manifest(
    const std::filesystem::path& dir);

struct RegisteredConversion {
  std::string plugin_id;
  std::string action_id;
  std::string from;
  std::string to;
  bool override = false;
  PluginManifest manifest;
  std::string executable_rel_path;

  std::string key() const { return from + "->" + to; }
};

class PluginRegistry {
 public:
  static PluginRegistry& instance();

  void clear();
  void register_plugin(const PluginManifest& manifest);
  void unregister_plugin(const std::string& plugin_id);

  const std::map<std::string, std::string>& supported_input() const {
    return supported_input_;
  }
  const std::map<std::string, std::string>& platform_map() const {
    return platform_map_;
  }
  const std::map<std::string, std::string>& format_colors() const {
    return format_colors_;
  }
  const std::map<std::string, std::vector<std::string>>& conversion_map() const {
    return conversion_map_;
  }
  const RegisteredConversion* get_conversion(const std::string& from,
                                             const std::string& to) const;
  const RegisteredConversion* resolve_route(
      const std::string& from, const std::string& to,
      const std::set<std::string>& core_routes) const;
  bool has_override(const std::string& from, const std::string& to) const;
  const std::vector<PluginManifest>& active_plugins() const {
    return active_plugins_;
  }
  const PluginManifest* plugin_by_id(const std::string& plugin_id) const;

 private:
  void rebuild();
  std::vector<PluginManifest> active_plugins_;
  std::map<std::string, std::string> supported_input_;
  std::map<std::string, std::string> platform_map_;
  std::map<std::string, std::string> format_colors_;
  std::map<std::string, std::vector<std::string>> conversion_map_;
  std::map<std::string, RegisteredConversion> conversions_;
};

struct PluginArchiveLimits {
  int max_entries = 4096;
  int64_t max_total_bytes = 512LL * 1024 * 1024;
  int64_t max_entry_bytes = 256LL * 1024 * 1024;
};

struct PluginInstallResult {
  bool success = false;
  std::optional<PluginManifest> manifest;
  std::string error;
};

class PluginInstaller {
 public:
  using LogCallback = std::function<void(const std::string&)>;

  PluginInstaller(std::string plugins_dir, SemVer core_version,
                  PluginArchiveLimits limits = {},
                  LogCallback log = nullptr);

  PluginInstallResult install_from_archive(
      const std::string& archive_path,
      const std::string& expected_sha256 = "",
      const std::string& expected_id = "",
      std::optional<SemVer> expected_version = std::nullopt);
  PluginInstallResult install_from_bytes(
      const std::vector<uint8_t>& bytes,
      const std::string& expected_sha256 = "",
      const std::string& expected_id = "",
      std::optional<SemVer> expected_version = std::nullopt);

 private:
  std::string extract_safely(const std::vector<uint8_t>& bytes,
                             const std::string& staging,
                             std::string& error);
  std::string verify_binaries(const std::string& staging,
                              const PluginManifest& manifest);
  std::string commit(const std::string& staging,
                     const std::string& plugin_id);
  void make_executable(const std::string& staging,
                       const PluginManifest& manifest);
  void log(const std::string& message);

  std::string plugins_dir_;
  SemVer core_version_;
  PluginArchiveLimits limits_;
  LogCallback log_;
};

struct PluginRunResult {
  bool success = false;
  int exit_code = -1;
  std::string output_path;
  std::string error;
};

using PluginFieldValues = std::map<std::string, std::vector<std::string>>;

class PluginExecutor {
 public:
  explicit PluginExecutor(std::string plugins_dir);

  PluginRunResult run(
      const RegisteredConversion& conversion, const std::string& input_path,
      const std::string& output_path, const std::string& output_dir,
      const std::string& cue_path,
      const std::function<void(const std::string&)>& on_log = nullptr,
      const std::function<void(double)>& on_progress = nullptr);

  PluginRunResult run_action(
      const PluginManifest& manifest, const std::string& action_id,
      const PluginFieldValues& fields, const std::string& output_dir,
      const std::function<void(const std::string&)>& on_log = nullptr,
      const std::function<void(double)>& on_progress = nullptr);

 private:
  PluginRunResult run_execution(
      const std::string& plugin_id, const PluginExecution& execution,
      const std::string& input_path, const std::string& output_path,
      const std::string& output_dir, const std::string& cue_path,
      const PluginFieldValues& fields,
      const std::function<void(const std::string&)>& on_log,
      const std::function<void(double)>& on_progress);

  std::string plugins_dir_;
};

class PluginManager {
 public:
  static PluginManager& instance();

  void set_custom_plugins_dir(const std::string& dir);
  void clear_custom_plugins_dir();
  void set_core_version_override(const std::optional<SemVer>& version);
  std::string plugins_dir() const;
  SemVer core_version() const;

  void load_installed_plugins();
  bool install_plugin(const std::string& archive_path,
                      const std::string& expected_sha256 = "",
                      const std::string& expected_id = "",
                      std::optional<SemVer> expected_version = std::nullopt);
  PluginInstallResult install_plugin_detailed(
      const std::string& archive_path,
      const std::string& expected_sha256 = "",
      const std::string& expected_id = "",
      std::optional<SemVer> expected_version = std::nullopt);
  bool uninstall_plugin(const std::string& plugin_id);
  PluginExecutor executor() const;
  const std::vector<PluginManifest>& installed_plugins() const;

 private:
  std::optional<std::string> custom_plugins_dir_;
  std::optional<SemVer> core_version_override_;
};

struct PluginValidationResult {
  bool success = false;
  std::vector<std::string> errors;
  std::vector<std::string> warnings;
  std::optional<PluginManifest> manifest;

  nlohmann::json to_json() const;
};

struct PluginBuildResult {
  bool success = false;
  std::string error;
  std::vector<std::string> warnings;
  std::string output_path;
  std::string archive_sha256;
  int64_t archive_size = 0;
  std::optional<PluginManifest> manifest;
  std::optional<nlohmann::json> marketplace_entry;
};

std::optional<std::string> platform_key_from_executable(
    const std::string& rel_path);

class OrplugBuilder {
 public:
  using LogCallback = std::function<void(const std::string&)>;
  explicit OrplugBuilder(SemVer core_version = SemVer{3, 9, 0, {}, {}},
                         LogCallback log = nullptr);

  PluginBuildResult init(const std::string& target_dir,
                         const std::string& name = "",
                         const std::string& id = "",
                         const std::string& category = "");
  PluginValidationResult validate(const std::string& path);
  PluginBuildResult pack(const std::string& source_dir,
                         const std::string& output_path = "");

 private:
  PluginValidationResult validate_directory(const std::string& dir);
  PluginValidationResult validate_archive(const std::string& archive);
  nlohmann::json marketplace_entry(const PluginManifest& manifest,
                                   const std::string& sha256_hex,
                                   int64_t size) const;
  void log(const std::string& message);

  SemVer core_version_;
  LogCallback log_;
};

}  // namespace openrom
