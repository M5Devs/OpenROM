#include "plugin.h"

#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <regex>
#include <set>
#include <sstream>
#ifdef _WIN32
#include <process.h>
#endif
#include <thread>

#include "common.h"
#include "config.h"
#include "hash.h"
#include "process.h"
#include "tools.h"
#include "zip.h"

namespace openrom {
namespace {

const std::vector<std::string>& store_categories() {
  static const std::vector<std::string> categories = {
      "Nintendo", "Sega", "PlayStation", "Xbox", "Utility", "Patchers"};
  return categories;
}

std::string jstr(const nlohmann::json& json, const char* key,
                 const std::string& fallback = "") {
  if (!json.is_object()) return fallback;
  const auto it = json.find(key);
  if (it == json.end() || !it->is_string()) return fallback;
  return it->get<std::string>();
}

bool jbool(const nlohmann::json& json, const char* key, bool fallback = false) {
  if (!json.is_object()) return fallback;
  const auto it = json.find(key);
  if (it == json.end() || !it->is_boolean()) return fallback;
  return it->get<bool>();
}

std::string slugify(const std::string& value) {
  std::string out;
  bool dash = false;
  for (unsigned char c : lower_ascii(value)) {
    if (std::isalnum(c) || c == '_' || c == '-') {
      out.push_back(static_cast<char>(c));
      dash = false;
    } else if (!dash) {
      out.push_back('-');
      dash = true;
    }
  }
  while (!out.empty() && out.front() == '-') out.erase(out.begin());
  while (!out.empty() && out.back() == '-') out.pop_back();
  return out;
}

std::string title_case(const std::string& slug) {
  std::string out;
  bool start = true;
  for (char c : slug) {
    if (c == '-' || c == '_') {
      out.push_back(' ');
      start = true;
    } else {
      out.push_back(start ? static_cast<char>(std::toupper(static_cast<unsigned char>(c))) : c);
      start = false;
    }
  }
  return out;
}

bool is_unsafe_relative_path(const std::string& path) {
  const std::string value = trim(path);
  if (value.empty()) return true;
  if (value[0] == '/' || value[0] == '\\') return true;
  static const std::regex drive(R"(^[a-zA-Z]:)");
  if (std::regex_search(value, drive)) return true;
  std::stringstream stream(value);
  std::string segment;
  while (std::getline(stream, segment, '/')) {
    if (segment == "..") return true;
  }
  std::stringstream back(value);
  while (std::getline(back, segment, '\\')) {
    if (segment == "..") return true;
  }
  return false;
}

bool is_hex64(const std::string& value) {
  static const std::regex hex(R"(^[0-9a-fA-F]{64}$)");
  return std::regex_match(trim(value), hex);
}

std::vector<std::string> split_identifiers(const std::string& value) {
  if (value.empty()) return {};
  std::vector<std::string> out;
  std::stringstream stream(value);
  std::string part;
  while (std::getline(stream, part, '.')) out.push_back(part);
  return out;
}

std::string join(const std::vector<std::string>& values,
                 const std::string& separator) {
  std::string out;
  for (size_t i = 0; i < values.size(); ++i) {
    if (i) out += separator;
    out += values[i];
  }
  return out;
}

std::string sha256_bytes(const std::vector<uint8_t>& bytes) {
  Sha256 sha;
  if (!bytes.empty()) sha.update(bytes.data(), bytes.size());
  const auto digest = sha.final();
  static const char* digits = "0123456789abcdef";
  std::string out;
  out.reserve(64);
  for (uint8_t byte : digest) {
    out.push_back(digits[byte >> 4]);
    out.push_back(digits[byte & 0x0F]);
  }
  return out;
}

std::string read_text_file(const std::string& path) {
  std::ifstream in(from_utf8(path), std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in), {});
}

bool write_text_file(const std::string& path, const std::string& content) {
  std::ofstream out(from_utf8(path), std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out << content;
  return static_cast<bool>(out);
}

std::string unique_suffix() {
  static std::atomic<uint64_t> counter{0};
  const auto now = std::chrono::duration_cast<std::chrono::microseconds>(
                       std::chrono::system_clock::now().time_since_epoch())
                       .count();
  return std::to_string(now) + "-" + std::to_string(counter++);
}

std::string basename_path(const std::string& value) {
  const auto slash = value.find_last_of("/\\");
  return slash == std::string::npos ? value : value.substr(slash + 1);
}

std::string relative_posix(const fs::path& root, const fs::path& file) {
  std::error_code ec;
  const fs::path relative = fs::relative(file, root, ec);
  if (ec) return file.filename().string();
  std::string out = to_utf8(relative);
  std::replace(out.begin(), out.end(), '\\', '/');
  return out;
}

bool path_inside(const fs::path& root, const fs::path& child) {
  const std::string root_text = to_utf8(root);
  const std::string child_text = to_utf8(child);
  if (child_text == root_text) return true;
  const std::string prefix =
      root_text + static_cast<char>(fs::path::preferred_separator);
  return child_text.rfind(prefix, 0) == 0;
}

bool ensure_executable(const std::string& path) {
#ifndef _WIN32
  std::error_code ec;
  fs::permissions(from_utf8(path),
                  fs::perms::owner_exec | fs::perms::group_exec |
                      fs::perms::others_exec,
                  fs::perm_options::add, ec);
  return !ec;
#else
  (void)path;
  return true;
#endif
}

std::vector<std::string> tokenize_legacy(const std::string& value) {
  std::vector<std::string> tokens;
  std::string buffer;
  bool in_double = false;
  bool in_single = false;
  for (char c : value) {
    if (c == '"' && !in_single) in_double = !in_double;
    else if (c == '\'' && !in_double) in_single = !in_single;
    else if (c == ' ' && !in_double && !in_single) {
      if (!buffer.empty()) {
        tokens.push_back(buffer);
        buffer.clear();
      }
    } else {
      buffer.push_back(c);
    }
  }
  if (!buffer.empty()) tokens.push_back(buffer);
  return tokens;
}

PluginArg legacy_token_to_arg(const std::string& token) {
  if (token == "{bin}") return {PluginArgKind::Executable, "", ""};
  if (token == "{in}") return {PluginArgKind::Input, "", ""};
  if (token == "{out}") return {PluginArgKind::Output, "", ""};
  if (token == "{outdir}") return {PluginArgKind::OutputDir, "", ""};
  if (token == "{cue}" || token == "{out_cue}") return {PluginArgKind::Cue, "", ""};
  return {PluginArgKind::Literal, token, ""};
}

std::string find_runtime(const std::string& name, std::string& error) {
  const char* override_env = nullptr;
  if (name == "python") override_env = std::getenv("OPENROM_PYTHON");
  else if (name == "node") override_env = std::getenv("OPENROM_NODE");
  else if (name == "quickjs") override_env = std::getenv("OPENROM_QJS");
  if (override_env && *override_env) {
    if (fs::is_regular_file(from_utf8(override_env))) return override_env;
    error = std::string("Configured runtime path does not exist: ") +
            override_env;
    return {};
  }

  std::vector<std::string> candidates;
  if (name == "python") candidates = {"python3", "python"};
  else if (name == "node") candidates = {"node", "nodejs"};
  else if (name == "quickjs") candidates = {"qjs", "quickjs"};
  else candidates = {name};

  ToolResolver resolver;
  for (const auto& candidate : candidates) {
    const std::string resolved = resolver.resolve(candidate);
    if (resolved != candidate && fs::is_regular_file(from_utf8(resolved))) {
      return resolved;
    }
    if (fs::is_regular_file(from_utf8(candidate))) return candidate;
  }

  const char* path_env = std::getenv("PATH");
  if (path_env) {
    const char separator =
#ifdef _WIN32
        ';';
#else
        ':';
#endif
    std::stringstream stream(path_env);
    std::string dir;
    while (std::getline(stream, dir, separator)) {
      if (dir.empty()) continue;
      for (const auto& candidate : candidates) {
        fs::path path = from_utf8(dir) / candidate;
#ifdef _WIN32
        const fs::path exe = path.string() + ".exe";
        if (fs::is_regular_file(exe)) return to_utf8(exe);
#endif
        if (fs::is_regular_file(path)) return to_utf8(path);
      }
    }
  }

  if (name == "python") {
    error =
        "Python 3 runtime not found. Install python3 or set OPENROM_PYTHON.";
  } else if (name == "node") {
    error = "Node.js runtime not found. Install node or set OPENROM_NODE.";
  } else if (name == "quickjs") {
    error = "QuickJS runtime not found. Install qjs or set OPENROM_QJS.";
  } else {
    error = "Runtime not found: " + name;
  }
  return {};
}

}  // namespace

std::optional<SemVer> SemVer::try_parse(const std::string& value) {
  static const std::regex pattern(
      R"(^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)(?:-((?:0|[1-9][0-9]*|[0-9]*[A-Za-z-][0-9A-Za-z-]*)(?:\.(?:0|[1-9][0-9]*|[0-9]*[A-Za-z-][0-9A-Za-z-]*))*))?(?:\+([0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*))?$)");
  std::smatch match;
  const std::string trimmed = trim(value);
  if (!std::regex_match(trimmed, match, pattern)) return std::nullopt;
  try {
    SemVer out;
    out.major = std::stoi(match[1].str());
    out.minor = std::stoi(match[2].str());
    out.patch = std::stoi(match[3].str());
    out.pre_release = split_identifiers(match[4].str());
    out.build = split_identifiers(match[5].str());
    return out;
  } catch (...) {
    return std::nullopt;
  }
}

std::optional<SemVer> SemVer::try_parse_loose(const std::string& value) {
  std::string trimmed = trim(value);
  if (!trimmed.empty() && (trimmed[0] == 'v' || trimmed[0] == 'V')) {
    trimmed.erase(trimmed.begin());
  }
  if (auto parsed = try_parse(trimmed)) return parsed;
  static const std::regex truncated(R"(^(\d+)\.(\d+)$)");
  std::smatch match;
  if (std::regex_match(trimmed, match, truncated)) {
    SemVer out;
    out.major = std::stoi(match[1].str());
    out.minor = std::stoi(match[2].str());
    return out;
  }
  return std::nullopt;
}

int SemVer::compare(const SemVer& other) const {
  if (major != other.major) return major < other.major ? -1 : 1;
  if (minor != other.minor) return minor < other.minor ? -1 : 1;
  if (patch != other.patch) return patch < other.patch ? -1 : 1;
  if (pre_release.empty() && other.pre_release.empty()) return 0;
  if (pre_release.empty()) return 1;
  if (other.pre_release.empty()) return -1;
  const size_t count = std::min(pre_release.size(), other.pre_release.size());
  for (size_t i = 0; i < count; ++i) {
    const std::string& a = pre_release[i];
    const std::string& b = other.pre_release[i];
    const bool a_numeric = !a.empty() &&
                           std::all_of(a.begin(), a.end(), [](unsigned char c) {
                             return std::isdigit(c) != 0;
                           });
    const bool b_numeric = !b.empty() &&
                           std::all_of(b.begin(), b.end(), [](unsigned char c) {
                             return std::isdigit(c) != 0;
                           });
    if (a_numeric && b_numeric) {
      const long long av = std::stoll(a);
      const long long bv = std::stoll(b);
      if (av != bv) return av < bv ? -1 : 1;
    } else if (a_numeric) {
      return -1;
    } else if (b_numeric) {
      return 1;
    } else if (a != b) {
      return a < b ? -1 : 1;
    }
  }
  if (pre_release.size() == other.pre_release.size()) return 0;
  return pre_release.size() < other.pre_release.size() ? -1 : 1;
}

std::string SemVer::to_string() const {
  std::string out = std::to_string(major) + "." + std::to_string(minor) + "." +
                    std::to_string(patch);
  if (!pre_release.empty()) out += "-" + join(pre_release, ".");
  if (!build.empty()) out += "+" + join(build, ".");
  return out;
}

std::string plugin_arg_kind_name(PluginArgKind kind) {
  switch (kind) {
    case PluginArgKind::Executable: return "executable";
    case PluginArgKind::Literal: return "literal";
    case PluginArgKind::Input: return "input";
    case PluginArgKind::Output: return "output";
    case PluginArgKind::OutputDir: return "outputDir";
    case PluginArgKind::Cue: return "cue";
    case PluginArgKind::InputName: return "inputName";
    case PluginArgKind::OutputName: return "outputName";
    case PluginArgKind::Field: return "field";
    case PluginArgKind::FieldList: return "fieldList";
  }
  return "literal";
}

std::optional<PluginArgKind> plugin_arg_kind_from_name(const std::string& name) {
  for (auto kind : {PluginArgKind::Executable, PluginArgKind::Literal,
                    PluginArgKind::Input, PluginArgKind::Output,
                    PluginArgKind::OutputDir, PluginArgKind::Cue,
                    PluginArgKind::InputName, PluginArgKind::OutputName,
                    PluginArgKind::Field, PluginArgKind::FieldList}) {
    if (plugin_arg_kind_name(kind) == name) return kind;
  }
  return std::nullopt;
}

std::string plugin_execution_kind_name(PluginExecutionKind kind) {
  switch (kind) {
    case PluginExecutionKind::Process: return "process";
    case PluginExecutionKind::Python: return "python";
    case PluginExecutionKind::Javascript: return "javascript";
    case PluginExecutionKind::Wasm: return "wasm";
    case PluginExecutionKind::Library: return "library";
  }
  return "process";
}

std::optional<PluginExecutionKind> plugin_execution_kind_from_name(
    const std::string& name) {
  for (auto kind : {PluginExecutionKind::Process, PluginExecutionKind::Python,
                    PluginExecutionKind::Javascript, PluginExecutionKind::Wasm,
                    PluginExecutionKind::Library}) {
    if (plugin_execution_kind_name(kind) == name) return kind;
  }
  return std::nullopt;
}

PluginArg PluginArg::from_json(const nlohmann::json& json) {
  PluginArg arg;
  arg.kind = plugin_arg_kind_from_name(jstr(json, "kind")).value_or(
      PluginArgKind::Literal);
  arg.value = jstr(json, "value");
  arg.field = jstr(json, "field");
  return arg;
}

nlohmann::json PluginArg::to_json() const {
  nlohmann::json json{{"kind", plugin_arg_kind_name(kind)}};
  if (kind == PluginArgKind::Literal) json["value"] = value;
  if (kind == PluginArgKind::Field || kind == PluginArgKind::FieldList) {
    json["field"] = field;
  }
  return json;
}

std::optional<std::string> PluginArg::resolve(
    const std::map<PluginArgKind, std::string>& values) const {
  if (kind == PluginArgKind::Literal) return value;
  const auto it = values.find(kind);
  if (it == values.end()) return std::nullopt;
  return it->second;
}

PluginEnvironment PluginEnvironment::from_json(const nlohmann::json& json) {
  return {jstr(json, "executable"), jstr(json, "sha256")};
}

nlohmann::json PluginEnvironment::to_json() const {
  return {{"executable", executable}, {"sha256", sha256}};
}

PluginRuntime PluginRuntime::from_json(const nlohmann::json& json) {
  return {jstr(json, "name"), jstr(json, "version")};
}

nlohmann::json PluginRuntime::to_json() const {
  nlohmann::json json{{"name", name}};
  if (!version.empty()) json["version"] = version;
  return json;
}

PluginLimits PluginLimits::from_json(const nlohmann::json& json) {
  PluginLimits limits;
  if (json.is_object()) {
    if (json.contains("wallClockSeconds") && json["wallClockSeconds"].is_number_integer()) {
      limits.wall_clock_seconds = json["wallClockSeconds"].get<int>();
    }
    if (json.contains("cpuSeconds") && json["cpuSeconds"].is_number_integer()) {
      limits.cpu_seconds = json["cpuSeconds"].get<int>();
    }
    if (json.contains("memoryMb") && json["memoryMb"].is_number_integer()) {
      limits.memory_mb = json["memoryMb"].get<int>();
    }
  }
  return limits;
}

nlohmann::json PluginLimits::to_json() const {
  nlohmann::json json = nlohmann::json::object();
  if (wall_clock_seconds > 0) json["wallClockSeconds"] = wall_clock_seconds;
  if (cpu_seconds > 0) json["cpuSeconds"] = cpu_seconds;
  if (memory_mb > 0) json["memoryMb"] = memory_mb;
  return json;
}

PluginExecution PluginExecution::from_json(const nlohmann::json& json) {
  PluginExecution execution;
  execution.kind = plugin_execution_kind_from_name(jstr(json, "kind", "process"))
                       .value_or(PluginExecutionKind::Process);
  if (json.contains("environments") && json["environments"].is_object()) {
    for (const auto& [key, value] : json["environments"].items()) {
      execution.environments[key] = PluginEnvironment::from_json(value);
    }
  }
  if (json.contains("runtime") && json["runtime"].is_object()) {
    execution.runtime = PluginRuntime::from_json(json["runtime"]);
  }
  execution.entrypoint = jstr(json, "entrypoint");
  execution.module = jstr(json, "module");
  if (json.contains("imports") && json["imports"].is_array()) {
    for (const auto& value : json["imports"]) {
      if (value.is_string()) execution.imports.push_back(value.get<std::string>());
    }
  }
  if (json.contains("permissions") && json["permissions"].is_array()) {
    for (const auto& value : json["permissions"]) {
      if (value.is_string()) {
        execution.permissions.push_back(value.get<std::string>());
      }
    }
  }
  if (json.contains("limits") && json["limits"].is_object()) {
    execution.limits = PluginLimits::from_json(json["limits"]);
  }
  if (json.contains("args") && json["args"].is_array()) {
    for (const auto& value : json["args"]) {
      if (value.is_object()) execution.args.push_back(PluginArg::from_json(value));
    }
  }
  if (json.contains("successExitCodes") && json["successExitCodes"].is_array()) {
    execution.success_exit_codes.clear();
    for (const auto& value : json["successExitCodes"]) {
      if (value.is_number_integer()) {
        execution.success_exit_codes.push_back(value.get<int>());
      }
    }
    if (execution.success_exit_codes.empty()) execution.success_exit_codes = {0};
  }
  if (json.contains("timeoutSeconds") && json["timeoutSeconds"].is_number()) {
    execution.timeout_seconds = json["timeoutSeconds"].get<int>();
  }
  if (json.contains("environment") && json["environment"].is_object()) {
    for (const auto& [key, value] : json["environment"].items()) {
      execution.environment[key] = value.is_string()
                                       ? value.get<std::string>()
                                       : value.dump();
    }
  }
  return execution;
}

nlohmann::json PluginExecution::to_json() const {
  nlohmann::json environments = nlohmann::json::object();
  for (const auto& [key, value] : this->environments) {
    environments[key] = value.to_json();
  }
  nlohmann::json args = nlohmann::json::array();
  for (const auto& arg : this->args) args.push_back(arg.to_json());
  nlohmann::json json{{"kind", plugin_execution_kind_name(kind)}};
  if (!environments.empty()) json["environments"] = environments;
  if (!runtime.name.empty()) json["runtime"] = runtime.to_json();
  if (!entrypoint.empty()) json["entrypoint"] = entrypoint;
  if (!module.empty()) json["module"] = module;
  if (!imports.empty()) json["imports"] = imports;
  if (!permissions.empty()) json["permissions"] = permissions;
  if (limits.wall_clock_seconds > 0 || limits.cpu_seconds > 0 ||
      limits.memory_mb > 0) {
    json["limits"] = limits.to_json();
  }
  json["args"] = args;
  json["successExitCodes"] = success_exit_codes;
  if (timeout_seconds > 0) json["timeoutSeconds"] = timeout_seconds;
  if (!environment.empty()) json["environment"] = environment;
  return json;
}

std::optional<PluginEnvironment> PluginExecution::current_environment() const {
  const auto it = environments.find(current_platform_key());
  return it == environments.end() ? std::nullopt
                                  : std::optional<PluginEnvironment>(it->second);
}

bool PluginExecution::supports_current_platform() const {
  if (kind != PluginExecutionKind::Process) return true;
  return current_environment().has_value();
}

PluginRoute PluginRoute::from_json(const nlohmann::json& json) {
  PluginRoute route;
  route.from = upper_ascii(jstr(json, "from"));
  route.to = upper_ascii(jstr(json, "to"));
  route.override = jbool(json, "override");
  return route;
}

nlohmann::json PluginRoute::to_json() const {
  nlohmann::json json{{"from", from}, {"to", to}};
  if (override) json["override"] = true;
  return json;
}

PluginExtension PluginExtension::from_json(const nlohmann::json& json) {
  PluginExtension extension;
  extension.ext = jstr(json, "ext");
  extension.format = jstr(json, "format");
  extension.platform = jstr(json, "platform");
  extension.color = jstr(json, "color", "#7a8a9a");
  return extension;
}

nlohmann::json PluginExtension::to_json() const {
  return {{"ext", ext}, {"format", format}, {"platform", platform},
          {"color", color}};
}

PluginPublisher PluginPublisher::legacy(const std::string& author) {
  return {slugify(author), author.empty() ? "Unknown" : author, false};
}

PluginPublisher PluginPublisher::from_json(const nlohmann::json& json) {
  return {jstr(json, "id"), jstr(json, "name"), jbool(json, "verified")};
}

nlohmann::json PluginPublisher::to_json() const {
  return {{"id", id}, {"name", name}, {"verified", verified}};
}

PluginUiOption PluginUiOption::from_json(const nlohmann::json& json) {
  return {jstr(json, "value"), jstr(json, "label")};
}

nlohmann::json PluginUiOption::to_json() const {
  return {{"value", value}, {"label", label}};
}

PluginUiElement PluginUiElement::from_json(const nlohmann::json& json) {
  PluginUiElement element;
  element.type = jstr(json, "type");
  element.id = jstr(json, "id");
  element.label = jstr(json, "label");
  element.description = jstr(json, "description");
  element.multiple = jbool(json, "multiple");
  element.mode = jstr(json, "mode", "open");
  element.required = jbool(json, "required");
  element.placeholder = jstr(json, "placeholder");
  element.action = jstr(json, "action");
  element.primary = jbool(json, "primary");
  element.text = jstr(json, "text");
  if (json.contains("extensions") && json["extensions"].is_array()) {
    for (const auto& value : json["extensions"]) {
      if (value.is_string()) element.extensions.push_back(value.get<std::string>());
    }
  }
  if (json.contains("options") && json["options"].is_array()) {
    for (const auto& value : json["options"]) {
      if (value.is_object()) element.options.push_back(PluginUiOption::from_json(value));
    }
  }
  if (json.contains("default")) {
    if (json["default"].is_boolean()) {
      element.default_bool = json["default"].get<bool>();
    } else if (json["default"].is_string()) {
      element.default_value = json["default"].get<std::string>();
    }
  }
  return element;
}

nlohmann::json PluginUiElement::to_json() const {
  nlohmann::json json{{"type", type}};
  if (!id.empty()) json["id"] = id;
  if (!label.empty()) json["label"] = label;
  if (!description.empty()) json["description"] = description;
  if (type == "filePicker") {
    if (!extensions.empty()) json["extensions"] = extensions;
    if (multiple) json["multiple"] = true;
    if (mode != "open") json["mode"] = mode;
  }
  if (type == "filePicker" || type == "folderPicker" || type == "textField") {
    if (required) json["required"] = true;
  }
  if (type == "dropdown") {
    nlohmann::json options = nlohmann::json::array();
    for (const auto& option : this->options) options.push_back(option.to_json());
    json["options"] = options;
    if (!default_value.empty()) json["default"] = default_value;
  }
  if (type == "checkbox") {
    if (default_bool) json["default"] = true;
  }
  if (type == "textField") {
    if (!placeholder.empty()) json["placeholder"] = placeholder;
    if (!default_value.empty()) json["default"] = default_value;
  }
  if (type == "button") {
    json["action"] = action;
    if (primary) json["primary"] = true;
  }
  if (type == "note") json["text"] = text;
  return json;
}

PluginUiSection PluginUiSection::from_json(const nlohmann::json& json) {
  PluginUiSection section;
  section.title = jstr(json, "title");
  section.description = jstr(json, "description");
  if (json.contains("elements") && json["elements"].is_array()) {
    for (const auto& value : json["elements"]) {
      if (value.is_object()) section.elements.push_back(PluginUiElement::from_json(value));
    }
  }
  return section;
}

nlohmann::json PluginUiSection::to_json() const {
  nlohmann::json json = nlohmann::json::object();
  if (!title.empty()) json["title"] = title;
  if (!description.empty()) json["description"] = description;
  nlohmann::json elements = nlohmann::json::array();
  for (const auto& element : this->elements) elements.push_back(element.to_json());
  json["elements"] = elements;
  return json;
}

PluginUiTab PluginUiTab::from_json(const nlohmann::json& json) {
  PluginUiTab tab;
  tab.id = jstr(json, "id");
  tab.label = jstr(json, "label");
  tab.description = jstr(json, "description");
  if (json.contains("sections") && json["sections"].is_array()) {
    for (const auto& value : json["sections"]) {
      if (value.is_object()) tab.sections.push_back(PluginUiSection::from_json(value));
    }
  }
  return tab;
}

nlohmann::json PluginUiTab::to_json() const {
  nlohmann::json sections = nlohmann::json::array();
  for (const auto& section : this->sections) sections.push_back(section.to_json());
  nlohmann::json json{{"id", id}, {"label", label}, {"sections", sections}};
  if (!description.empty()) json["description"] = description;
  return json;
}

PluginUi PluginUi::from_json(const nlohmann::json& json) {
  PluginUi ui;
  ui.title = jstr(json, "title");
  ui.description = jstr(json, "description");
  if (json.contains("tabs") && json["tabs"].is_array()) {
    for (const auto& value : json["tabs"]) {
      if (value.is_object()) ui.tabs.push_back(PluginUiTab::from_json(value));
    }
  }
  return ui;
}

nlohmann::json PluginUi::to_json() const {
  nlohmann::json tabs = nlohmann::json::array();
  for (const auto& tab : this->tabs) tabs.push_back(tab.to_json());
  nlohmann::json json{{"tabs", tabs}};
  if (!title.empty()) json["title"] = title;
  if (!description.empty()) json["description"] = description;
  return json;
}

PluginAction PluginAction::from_json(const nlohmann::json& json) {
  PluginAction action;
  action.id = jstr(json, "id");
  action.label = jstr(json, "label");
  action.description = jstr(json, "description");
  if (json.contains("routes") && json["routes"].is_array()) {
    for (const auto& value : json["routes"]) {
      if (value.is_object()) action.routes.push_back(PluginRoute::from_json(value));
    }
  }
  if (json.contains("execution") && json["execution"].is_object()) {
    action.execution = PluginExecution::from_json(json["execution"]);
  }
  return action;
}

nlohmann::json PluginAction::to_json() const {
  nlohmann::json routes = nlohmann::json::array();
  for (const auto& route : this->routes) routes.push_back(route.to_json());
  nlohmann::json json{{"id", id}, {"execution", execution.to_json()}};
  if (!label.empty()) json["label"] = label;
  if (!description.empty()) json["description"] = description;
  if (!routes.empty()) json["routes"] = routes;
  return json;
}

PluginManifest PluginManifest::from_json(const nlohmann::json& json) {
  PluginManifest manifest;
  manifest.schema_version = json.value("schemaVersion", 2);
  manifest.id = jstr(json, "id");
  manifest.name = jstr(json, "name");
  manifest.version = SemVer::try_parse(jstr(json, "version")).value_or(SemVer{});
  manifest.min_core_version = SemVer::try_parse_loose(jstr(json, "minCoreVersion"));
  manifest.description = jstr(json, "description");
  manifest.publisher = json.contains("publisher") && json["publisher"].is_object()
                           ? PluginPublisher::from_json(json["publisher"])
                           : PluginPublisher::legacy(jstr(json, "author"));
  manifest.category = jstr(json, "category");
  if (json.contains("extensions") && json["extensions"].is_array()) {
    for (const auto& value : json["extensions"]) {
      if (value.is_object()) manifest.extensions.push_back(PluginExtension::from_json(value));
    }
  }

  const bool structured = json.contains("routes") || json.contains("execution") ||
                          json.contains("actions") || json.value("schemaVersion", 0) >= 2;
  if (structured) {
    if (json.contains("routes") && json["routes"].is_array()) {
      for (const auto& value : json["routes"]) {
        if (value.is_object()) manifest.routes.push_back(PluginRoute::from_json(value));
      }
    }
    manifest.has_execution = json.contains("execution") && json["execution"].is_object();
    if (manifest.has_execution) {
      manifest.execution = PluginExecution::from_json(json["execution"]);
    }
    if (json.contains("actions") && json["actions"].is_array()) {
      for (const auto& value : json["actions"]) {
        if (value.is_object()) manifest.actions.push_back(PluginAction::from_json(value));
      }
    }
    if (json.contains("ui")) {
      if (json["ui"].is_object()) {
        manifest.ui = PluginUi::from_json(json["ui"]);
        if (manifest.ui->tabs.empty()) {
          manifest.ui_error = "Plugin \"ui.tabs\" must contain at least one tab.";
        }
      } else if (json["ui"].is_string()) {
        manifest.ui_file = json["ui"].get<std::string>();
      } else {
        manifest.ui_error = "Plugin \"ui\" must be an object or a ui.json path.";
      }
    }
    return manifest;
  }

  manifest.schema_version = 1;
  manifest.has_execution = true;
  if (json.contains("binaries") && json["binaries"].is_object()) {
    for (const auto& [key, value] : json["binaries"].items()) {
      manifest.execution.environments[key] = PluginEnvironment::from_json(value);
    }
  }
  std::string template_text;
  if (json.contains("conversions") && json["conversions"].is_array()) {
    for (const auto& value : json["conversions"]) {
      if (!value.is_object()) continue;
      manifest.routes.push_back(PluginRoute::from_json(value));
      if (template_text.empty()) template_text = jstr(value, "command");
    }
  }
  if (!template_text.empty()) {
    std::set<PluginArgKind> seen;
    for (const auto& token : tokenize_legacy(template_text)) {
      PluginArg arg = legacy_token_to_arg(token);
      if (arg.kind != PluginArgKind::Literal && !seen.insert(arg.kind).second) {
        continue;
      }
      manifest.execution.args.push_back(arg);
    }
  }
  return manifest;
}

nlohmann::json PluginManifest::to_json() const {
  nlohmann::json routes = nlohmann::json::array();
  for (const auto& route : this->routes) routes.push_back(route.to_json());
  nlohmann::json extensions = nlohmann::json::array();
  for (const auto& extension : this->extensions) extensions.push_back(extension.to_json());
  nlohmann::json json{{"schemaVersion", schema_version},
                      {"id", id},
                      {"name", name},
                      {"version", version.to_string()},
                      {"minCoreVersion",
                       min_core_version ? min_core_version->to_string() : ""},
                      {"description", description},
                      {"publisher", publisher.to_json()},
                      {"routes", routes},
                      {"extensions", extensions}};
  if (has_execution) json["execution"] = execution.to_json();
  if (!actions.empty()) {
    nlohmann::json actions_json = nlohmann::json::array();
    for (const auto& action : actions) actions_json.push_back(action.to_json());
    json["actions"] = actions_json;
  }
  if (ui) {
    json["ui"] = ui->to_json();
  } else if (!ui_file.empty()) {
    json["ui"] = ui_file;
  }
  if (!category.empty()) json["category"] = category;
  return json;
}

const PluginAction* PluginManifest::find_action(const std::string& action_id) const {
  for (const auto& action : actions) {
    if (action.id == action_id) return &action;
  }
  return nullptr;
}

std::vector<const PluginExecution*> PluginManifest::executions() const {
  std::vector<const PluginExecution*> out;
  if (has_execution) out.push_back(&execution);
  for (const auto& action : actions) out.push_back(&action.execution);
  return out;
}

bool PluginManifest::supports_host_platform() const {
  const auto all = executions();
  if (all.empty()) return false;
  for (const auto* execution : all) {
    if (!execution->supports_current_platform()) return false;
  }
  return true;
}

bool PluginManifest::load_ui_from_json(const nlohmann::json& json,
                                       std::string& error) {
  if (!json.is_object()) {
    error = "Plugin UI descriptor must be a JSON object.";
    return false;
  }
  PluginUi parsed = PluginUi::from_json(json);
  if (parsed.tabs.empty()) {
    error = "Plugin UI descriptor must contain at least one tab.";
    return false;
  }
  ui = std::move(parsed);
  ui_error.clear();
  return true;
}

bool PluginManifest::load_ui_from_directory(const std::string& plugin_dir,
                                            std::string& error) {
  if (ui || ui_file.empty()) return true;
  if (is_unsafe_relative_path(ui_file)) {
    error = "Plugin \"ui\" sidecar must be a relative path inside the plugin.";
    return false;
  }
  if (lower_ascii(from_utf8(ui_file).extension().string()) != ".json") {
    error = "Plugin \"ui\" sidecar must end in .json.";
    return false;
  }
  std::error_code ec;
  const fs::path root = fs::weakly_canonical(from_utf8(plugin_dir), ec);
  const fs::path file = fs::weakly_canonical(root / from_utf8(ui_file), ec);
  if (ec || !path_inside(root, file)) {
    error = "Plugin \"ui\" sidecar escapes the plugin directory.";
    return false;
  }
  if (!fs::is_regular_file(file, ec)) {
    error = "Plugin UI sidecar not found: " + ui_file;
    return false;
  }
  try {
    const nlohmann::json raw =
        nlohmann::json::parse(read_text_file(to_utf8(file)));
    return load_ui_from_json(raw, error);
  } catch (const std::exception& e) {
    error = std::string("Malformed plugin UI sidecar: ") + e.what();
    return false;
  }
}

std::vector<std::string> PluginManifest::validate() const {
  std::vector<std::string> errors;
  if (schema_version > 3) {
    errors.push_back("Plugin \"schemaVersion\" " +
                     std::to_string(schema_version) +
                     " is newer than this build supports (3).");
  }
  if (trim(id).empty()) {
    errors.push_back("Plugin \"id\" is required.");
  } else {
    static const std::regex pattern(R"(^[a-z0-9_-]+$)");
    if (!std::regex_match(id, pattern)) {
      errors.push_back(
          "Plugin \"id\" must match ^[a-z0-9_-]+$ (lowercase letters, digits, \"_\" or \"-\").");
    }
  }
  if (trim(name).empty()) errors.push_back("Plugin \"name\" is required.");
  if (version.major == 0 && version.minor == 0 && version.patch == 0 &&
      version.to_string() != "0.0.0") {
    errors.push_back(
        "Plugin \"version\" must be a valid SemVer (e.g. \"1.2.0\").");
  }
  if (trim(publisher.id).empty()) {
    errors.push_back("Plugin \"publisher.id\" is required.");
  }
  if (!ui_error.empty()) errors.push_back(ui_error);

  const bool has_actions = !actions.empty();
  if (schema_version >= 3) {
    if (has_execution && has_actions) {
      errors.push_back(
          "Plugin must declare either \"execution\" or \"actions\", not both.");
    } else if (!has_execution && !has_actions) {
      errors.push_back(
          "Plugin must declare either \"execution\" or a non-empty \"actions\" array.");
    }
  } else if (!has_execution) {
    errors.push_back("Plugin \"execution\" is required.");
  }

  static const std::regex action_pattern(R"(^[a-z][a-z0-9_-]*$)");
  static const std::regex element_pattern(R"(^[a-z][a-z0-9_]*$)");
  static const std::set<std::string> allowed_permissions = {
      "fs.read:input", "fs.read:plugin", "fs.write:output",
      "fs.write:plugin", "net:download", "process:spawn"};

  std::set<std::string> action_ids;
  auto validate_execution = [&](const PluginExecution& exec,
                                const std::string& label) {
    if (exec.kind == PluginExecutionKind::Library) {
      errors.push_back(label + " uses unsupported execution kind \"library\".");
      return;
    }
    if (exec.kind == PluginExecutionKind::Process) {
      if (exec.environments.empty()) {
        errors.push_back(label +
                         ".environments must declare at least one platform binary.");
      }
      if (exec.args.empty()) {
        errors.push_back(label + ".args must contain at least one argument.");
      }
      if (schema_version >= 3 &&
          (exec.args.empty() ||
           exec.args.front().kind != PluginArgKind::Executable)) {
        errors.push_back(label +
                         ".args must start with an \"executable\" argument.");
      }
      for (const auto& [key, env] : exec.environments) {
        if (trim(env.executable).empty()) {
          errors.push_back("Plugin binary for \"" + key +
                           "\" is missing an \"executable\".");
        } else if (is_unsafe_relative_path(env.executable)) {
          errors.push_back("Plugin binary for \"" + key +
                           "\" must be a relative path inside the plugin (got \"" +
                           env.executable + "\").");
        }
        if (trim(env.sha256).empty()) {
          errors.push_back("Plugin binary for \"" + key +
                           "\" is missing a \"sha256\" checksum.");
        } else if (!is_hex64(env.sha256)) {
          errors.push_back("Plugin binary for \"" + key +
                           "\" has a malformed \"sha256\" (expected 64 hex chars).");
        }
      }
    } else if (exec.kind == PluginExecutionKind::Python) {
      if (exec.runtime.name != "python") {
        errors.push_back(label + ".runtime.name must be \"python\".");
      }
      if (exec.entrypoint.empty() || is_unsafe_relative_path(exec.entrypoint)) {
        errors.push_back(label +
                         ".entrypoint must be a relative path inside the plugin.");
      } else if (lower_ascii(from_utf8(exec.entrypoint).extension().string()) != ".py") {
        errors.push_back(label + ".entrypoint must end in .py.");
      }
    } else if (exec.kind == PluginExecutionKind::Javascript) {
      if (exec.runtime.name != "node" && exec.runtime.name != "quickjs") {
        errors.push_back(label +
                         ".runtime.name must be \"node\" or \"quickjs\".");
      }
      if (exec.entrypoint.empty() || is_unsafe_relative_path(exec.entrypoint)) {
        errors.push_back(label +
                         ".entrypoint must be a relative path inside the plugin.");
      } else {
        const std::string ext =
            lower_ascii(from_utf8(exec.entrypoint).extension().string());
        if (ext != ".js" && ext != ".mjs" && ext != ".cjs") {
          errors.push_back(label +
                           ".entrypoint must end in .js, .mjs or .cjs.");
        }
      }
    } else if (exec.kind == PluginExecutionKind::Wasm) {
      if (exec.module.empty() || is_unsafe_relative_path(exec.module)) {
        errors.push_back(label +
                         ".module must be a relative path inside the plugin.");
      } else if (lower_ascii(from_utf8(exec.module).extension().string()) != ".wasm") {
        errors.push_back(label + ".module must end in .wasm.");
      }
    }
    if (exec.kind != PluginExecutionKind::Process && !exec.args.empty()) {
      for (const auto& arg : exec.args) {
        if (arg.kind == PluginArgKind::Executable) {
          errors.push_back(label +
                           " must not use the \"executable\" argument kind.");
          break;
        }
      }
    }
    if (exec.success_exit_codes.empty()) {
      errors.push_back(label + ".successExitCodes must not be empty.");
    }
    for (size_t i = 0; i < exec.args.size(); ++i) {
      const auto& arg = exec.args[i];
      if (arg.kind == PluginArgKind::Literal && arg.value.empty()) {
        errors.push_back(label + ".args contains an empty literal.");
      }
      if (arg.kind == PluginArgKind::Executable && i != 0) {
        errors.push_back(label +
                         ".args may only use the \"executable\" token as its first argument.");
      }
      if ((arg.kind == PluginArgKind::Field ||
           arg.kind == PluginArgKind::FieldList) &&
          arg.field.empty()) {
        errors.push_back(label + ".args " + plugin_arg_kind_name(arg.kind) +
                         " requires a non-empty \"field\".");
      }
    }
    std::set<std::string> seen_permissions;
    for (const auto& permission : exec.permissions) {
      if (!allowed_permissions.count(permission)) {
        errors.push_back(label + " has unknown permission \"" + permission +
                         "\".");
      }
      if (!seen_permissions.insert(permission).second) {
        errors.push_back(label + " lists duplicate permission \"" + permission +
                         "\".");
      }
    }
    if (exec.limits.wall_clock_seconds < 0 || exec.limits.cpu_seconds < 0 ||
        exec.limits.memory_mb < 0) {
      errors.push_back(label + ".limits values must be non-negative.");
    } else if (exec.limits.memory_mb > 0 && exec.limits.memory_mb < 16) {
      errors.push_back(label + ".limits.memoryMb must be at least 16.");
    }
  };

  if (has_execution) validate_execution(execution, "Plugin \"execution\"");
  for (const auto& action : actions) {
    const std::string label = "Action \"" + action.id + "\"";
    if (!action.label.empty() && trim(action.label).empty()) {
      errors.push_back(label + " label must not be blank.");
    }
    if (!std::regex_match(action.id, action_pattern)) {
      errors.push_back(
          "Action id must match ^[a-z][a-z0-9_-]*$ (got \"" + action.id +
          "\").");
    }
    if (!action_ids.insert(action.id).second) {
      errors.push_back("Duplicate action id \"" + action.id + "\".");
    }
    validate_execution(action.execution, label + " execution");
    for (const auto& route : action.routes) {
      if (trim(route.from).empty() || trim(route.to).empty()) {
        errors.push_back(label + " route \"from\"/\"to\" must not be empty.");
      }
    }
  }

  std::set<std::string> element_ids;
  std::set<std::string> tab_ids;
  if (ui) {
    if (ui->tabs.empty()) {
      errors.push_back("Plugin \"ui.tabs\" must contain at least one tab.");
    }
    for (const auto& tab : ui->tabs) {
      if (!std::regex_match(tab.id, action_pattern)) {
        errors.push_back("UI tab id must match ^[a-z][a-z0-9_-]*$ (got \"" +
                         tab.id + "\").");
      }
      if (!tab_ids.insert(tab.id).second) {
        errors.push_back("Duplicate UI tab id \"" + tab.id + "\".");
      }
      if (trim(tab.label).empty()) {
        errors.push_back("UI tab \"" + tab.id + "\" is missing a label.");
      }
      if (tab.sections.empty()) {
        errors.push_back("UI tab \"" + tab.id + "\" must contain a section.");
      }
      for (const auto& section : tab.sections) {
        if (section.elements.empty()) {
          errors.push_back("UI tab \"" + tab.id +
                           "\" has an empty section.");
        }
        for (const auto& element : section.elements) {
          static const std::set<std::string> types = {
              "filePicker", "folderPicker", "dropdown", "checkbox",
              "textField", "button", "note"};
          if (!types.count(element.type)) {
            errors.push_back("UI element has unknown type \"" + element.type +
                             "\".");
          }
          if (!element.id.empty()) {
            if (!std::regex_match(element.id, element_pattern)) {
              errors.push_back(
                  "UI element id must match ^[a-z][a-z0-9_]*$ (got \"" +
                  element.id + "\").");
            }
            if (!element_ids.insert(element.id).second) {
              errors.push_back("Duplicate UI element id \"" + element.id +
                               "\".");
            }
          }
          if (element.type != "note" && trim(element.id).empty()) {
            errors.push_back("UI element of type \"" + element.type +
                             "\" is missing an id.");
          }
          if (element.type != "note" && trim(element.label).empty()) {
            errors.push_back("UI element \"" + element.id +
                             "\" is missing a label.");
          }
          if (element.type == "dropdown" && element.options.empty()) {
            errors.push_back("UI dropdown \"" + element.id +
                             "\" must declare options.");
          }
          if (element.type == "button" && element.action.empty()) {
            errors.push_back("UI button \"" + element.id +
                             "\" is missing an action.");
          }
          if (element.type == "note" && element.text.empty()) {
            errors.push_back("UI note is missing text.");
          }
        }
      }
    }
    for (const auto& tab : ui->tabs) {
      for (const auto& section : tab.sections) {
        for (const auto& element : section.elements) {
          if (element.type == "button" && !element.action.empty() &&
              !action_ids.count(element.action)) {
            errors.push_back("UI button \"" + element.id +
                             "\" references unknown action \"" +
                             element.action + "\".");
          }
        }
      }
    }
  }

  auto validate_field_refs = [&](const PluginExecution& exec,
                                 const std::string& label) {
    for (const auto& arg : exec.args) {
      if (arg.kind != PluginArgKind::Field &&
          arg.kind != PluginArgKind::FieldList) {
        continue;
      }
      if (arg.field.empty()) continue;
      if (!element_ids.count(arg.field)) {
        errors.push_back(label + " references unknown UI field \"" +
                         arg.field + "\".");
      }
    }
  };
  if (ui || ui_file.empty()) {
    if (has_execution) validate_field_refs(execution, "Plugin \"execution\"");
    for (const auto& action : actions) {
      validate_field_refs(action.execution, "Action \"" + action.id + "\"");
    }
  }

  for (const auto& route : routes) {
    if (trim(route.from).empty() || trim(route.to).empty()) {
      errors.push_back("Plugin route \"from\"/\"to\" must not be empty.");
    }
  }
  for (const auto& extension : extensions) {
    if (trim(extension.ext).empty()) {
      errors.push_back("Extension \"ext\" cannot be empty.");
    }
    if (trim(extension.format).empty()) {
      errors.push_back("Extension \"format\" cannot be empty.");
    }
  }
  return errors;
}

fs::path find_plugin_manifest(const fs::path& dir) {
  std::error_code ec;
  const fs::path canonical = dir / "plugin.json";
  if (fs::is_regular_file(canonical, ec)) return canonical;
  const std::string name = dir.filename().string();
  if (!name.empty()) {
    const fs::path sidecar = dir / (name + ".plugin.json");
    if (fs::is_regular_file(sidecar, ec)) return sidecar;
  }
  return {};
}

std::string current_platform_key() {
#if defined(_WIN32)
#  if defined(_M_ARM64) || defined(__aarch64__)
  return "windows_arm64";
#  else
  return "windows_x64";
#  endif
#elif defined(__APPLE__)
#  if defined(__aarch64__) || defined(__arm64__)
  return "macos_arm64";
#  else
  return "macos_x64";
#  endif
#elif defined(__linux__)
#  if defined(__aarch64__)
  return "linux_arm64";
#  else
  return "linux_x64";
#  endif
#else
  return "";
#endif
}

PluginRegistry& PluginRegistry::instance() {
  static PluginRegistry registry;
  return registry;
}

void PluginRegistry::clear() {
  active_plugins_.clear();
  supported_input_.clear();
  platform_map_.clear();
  format_colors_.clear();
  conversion_map_.clear();
  conversions_.clear();
}

void PluginRegistry::register_plugin(const PluginManifest& manifest) {
  active_plugins_.erase(
      std::remove_if(active_plugins_.begin(), active_plugins_.end(),
                     [&](const PluginManifest& item) { return item.id == manifest.id; }),
      active_plugins_.end());
  active_plugins_.push_back(manifest);

  for (const auto& extension : manifest.extensions) {
    std::string clean = lower_ascii(extension.ext);
    if (!clean.empty() && clean[0] != '.') clean = "." + clean;
    const std::string format = upper_ascii(extension.format);
    supported_input_[clean] = format;
    platform_map_[format] = extension.platform;
    format_colors_[format] = extension.color;
  }
  auto register_routes = [&](const std::vector<PluginRoute>& routes,
                             const std::string& action_id,
                             const PluginExecution* execution) {
    for (const auto& route : routes) {
      const std::string from = upper_ascii(route.from);
      const std::string to = upper_ascii(route.to);
      auto& targets = conversion_map_[from];
      if (std::find(targets.begin(), targets.end(), to) == targets.end()) {
        targets.push_back(to);
      }
      RegisteredConversion conversion;
      conversion.plugin_id = manifest.id;
      conversion.action_id = action_id;
      conversion.from = from;
      conversion.to = to;
      conversion.override = route.override;
      conversion.manifest = manifest;
      if (execution) {
        if (const auto env = execution->current_environment()) {
          conversion.executable_rel_path = env->executable;
        }
      }
      conversions_[conversion.key()] = std::move(conversion);
    }
  };
  register_routes(manifest.routes, "",
                  manifest.has_execution ? &manifest.execution : nullptr);
  for (const auto& action : manifest.actions) {
    register_routes(action.routes, action.id, &action.execution);
  }
}

void PluginRegistry::unregister_plugin(const std::string& plugin_id) {
  active_plugins_.erase(
      std::remove_if(active_plugins_.begin(), active_plugins_.end(),
                     [&](const PluginManifest& item) { return item.id == plugin_id; }),
      active_plugins_.end());
  rebuild();
}

void PluginRegistry::rebuild() {
  const auto copy = active_plugins_;
  clear();
  for (const auto& plugin : copy) register_plugin(plugin);
}

const RegisteredConversion* PluginRegistry::get_conversion(
    const std::string& from, const std::string& to) const {
  const std::string key = upper_ascii(from) + "->" + upper_ascii(to);
  const auto it = conversions_.find(key);
  return it == conversions_.end() ? nullptr : &it->second;
}

const RegisteredConversion* PluginRegistry::resolve_route(
    const std::string& from, const std::string& to,
    const std::set<std::string>& core_routes) const {
  const RegisteredConversion* conversion = get_conversion(from, to);
  if (!conversion) return nullptr;
  if (conversion->override) return conversion;
  if (core_routes.count(conversion->key())) return nullptr;
  return conversion;
}

bool PluginRegistry::has_override(const std::string& from,
                                  const std::string& to) const {
  const RegisteredConversion* conversion = get_conversion(from, to);
  return conversion && conversion->override;
}

const PluginManifest* PluginRegistry::plugin_by_id(
    const std::string& plugin_id) const {
  for (const auto& plugin : active_plugins_) {
    if (plugin.id == plugin_id) return &plugin;
  }
  return nullptr;
}

PluginInstaller::PluginInstaller(std::string plugins_dir, SemVer core_version,
                                 PluginArchiveLimits limits, LogCallback log)
    : plugins_dir_(std::move(plugins_dir)),
      core_version_(std::move(core_version)),
      limits_(limits),
      log_(std::move(log)) {}

void PluginInstaller::log(const std::string& message) {
  if (log_) log_(message);
}

PluginInstallResult PluginInstaller::install_from_archive(
    const std::string& archive_path, const std::string& expected_sha256,
    const std::string& expected_id, std::optional<SemVer> expected_version) {
  std::ifstream in(from_utf8(archive_path), std::ios::binary);
  if (!in) {
    PluginInstallResult result;
    result.error = "Plugin archive not found: " + archive_path;
    return result;
  }
  std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(in)),
                             std::istreambuf_iterator<char>());
  return install_from_bytes(bytes, expected_sha256, expected_id,
                            expected_version);
}

PluginInstallResult PluginInstaller::install_from_bytes(
    const std::vector<uint8_t>& bytes, const std::string& expected_sha256,
    const std::string& expected_id, std::optional<SemVer> expected_version) {
  PluginInstallResult result;
  if (!expected_sha256.empty()) {
    const std::string actual = sha256_bytes(bytes);
    if (lower_ascii(actual) != lower_ascii(trim(expected_sha256))) {
      result.error = "Archive checksum mismatch (expected " +
                     trim(expected_sha256) + ", got " + actual + ").";
      return result;
    }
  }

  std::error_code ec;
  const fs::path staging_root = from_utf8(plugins_dir_) / ".staging";
  fs::create_directories(staging_root, ec);
  const fs::path staging = staging_root / ("stage-" + unique_suffix());
  fs::create_directories(staging, ec);
  auto cleanup = [&]() { fs::remove_all(staging, ec); };

  std::string extract_error;
  const std::string extraction = extract_safely(bytes, to_utf8(staging),
                                                extract_error);
  if (!extraction.empty()) {
    cleanup();
    result.error = extraction;
    return result;
  }

  const fs::path manifest_path = staging / "plugin.json";
  if (!fs::exists(manifest_path, ec)) {
    cleanup();
    result.error = "Archive does not contain a \"plugin.json\" manifest.";
    return result;
  }

  PluginManifest manifest;
  try {
    manifest = PluginManifest::from_json(
        nlohmann::json::parse(read_text_file(to_utf8(manifest_path))));
  } catch (const std::exception& e) {
    cleanup();
    result.error = std::string("Malformed \"plugin.json\": ") + e.what();
    return result;
  }

  std::string ui_error;
  if (!manifest.load_ui_from_directory(to_utf8(staging), ui_error)) {
    cleanup();
    result.error = "Manifest validation failed: " + ui_error;
    return result;
  }
  const auto errors = manifest.validate();
  if (!errors.empty()) {
    cleanup();
    result.error = "Manifest validation failed: " + join(errors, "; ");
    return result;
  }
  if (!expected_id.empty() && expected_id != manifest.id) {
    cleanup();
    result.error = "Plugin id mismatch: registry advertised \"" + expected_id +
                   "\" but archive declares \"" + manifest.id + "\".";
    return result;
  }
  if (expected_version && !(expected_version.value() == manifest.version)) {
    cleanup();
    result.error = "Plugin version mismatch: registry advertised " +
                   expected_version->to_string() + " but archive declares " +
                   manifest.version.to_string() + ".";
    return result;
  }
  if (manifest.min_core_version && core_version_ < *manifest.min_core_version) {
    cleanup();
    result.error = "Plugin \"" + manifest.id + "\" requires OpenROM core >= " +
                   manifest.min_core_version->to_string() + " (this build is " +
                   core_version_.to_string() + ").";
    return result;
  }

  const std::string binary_error = verify_binaries(to_utf8(staging), manifest);
  if (!binary_error.empty()) {
    cleanup();
    result.error = binary_error;
    return result;
  }
  if (manifest.execution.kind == PluginExecutionKind::Process &&
      !manifest.supports_host_platform()) {
    cleanup();
    result.error = "Plugin \"" + manifest.id + "\" has no build for platform \"" +
                   current_platform_key() + "\".";
    return result;
  }

  make_executable(to_utf8(staging), manifest);
  const std::string swap_error = commit(to_utf8(staging), manifest.id);
  if (!swap_error.empty()) {
    cleanup();
    result.error = swap_error;
    return result;
  }

  log("[PLUGIN] Installed \"" + manifest.name + "\" (" + manifest.id + ") v" +
      manifest.version.to_string() + ")");
  result.success = true;
  result.manifest = manifest;
  return result;
}

std::string PluginInstaller::extract_safely(const std::vector<uint8_t>& bytes,
                                            const std::string& staging,
                                            std::string& error) {
  std::error_code ec;
  const fs::path staging_root = from_utf8(plugins_dir_) / ".staging";
  fs::create_directories(staging_root, ec);
  const fs::path archive_path =
      staging_root / ("archive-" + unique_suffix() + ".orplug");
  {
    std::ofstream out(archive_path, std::ios::binary | std::ios::trunc);
    if (!out) {
      error = "Could not stage the plugin archive.";
      return error;
    }
    out.write(reinterpret_cast<const char*>(bytes.data()),
              static_cast<std::streamsize>(bytes.size()));
  }

  std::vector<ZipEntryMeta> entries;
  std::string zip_error;
  if (!zip_list_meta(to_utf8(archive_path), entries, zip_error)) {
    fs::remove(archive_path, ec);
    error = "Not a valid .orplug (ZIP) archive: " + zip_error;
    return error;
  }
  if (entries.empty()) {
    fs::remove(archive_path, ec);
    error = "Archive is empty.";
    return error;
  }
  if (static_cast<int>(entries.size()) > limits_.max_entries) {
    fs::remove(archive_path, ec);
    error = "Archive contains too many entries (limit " +
            std::to_string(limits_.max_entries) + ").";
    return error;
  }
  int64_t total = 0;
  for (const auto& entry : entries) {
    if (entry.is_symlink) {
      fs::remove(archive_path, ec);
      error = "Security error: archive contains a symbolic link (\"" +
              entry.name + "\").";
      return error;
    }
    if (entry.is_dir) continue;
    if (static_cast<int64_t>(entry.size) > limits_.max_entry_bytes) {
      fs::remove(archive_path, ec);
      error = "Archive entry \"" + entry.name +
              "\" exceeds the per-file size limit.";
      return error;
    }
    total += static_cast<int64_t>(entry.size);
    if (total > limits_.max_total_bytes) {
      fs::remove(archive_path, ec);
      error = "Archive exceeds the total uncompressed size limit.";
      return error;
    }
  }

  std::string extract_error;
  if (!zip_extract_to_dir(to_utf8(archive_path), staging, extract_error)) {
    fs::remove(archive_path, ec);
    if (extract_error.find("Zip Slip") != std::string::npos) {
      error = "Security error: entry escapes the plugin directory.";
    } else {
      error = "Not a valid .orplug (ZIP) archive: " + extract_error;
    }
    return error;
  }
  fs::remove(archive_path, ec);
  return "";
}

std::string PluginInstaller::verify_binaries(const std::string& staging,
                                             const PluginManifest& manifest) {
  std::error_code ec;
  const fs::path root = fs::weakly_canonical(from_utf8(staging), ec);
  for (const auto* execution : manifest.executions()) {
    if (execution->kind == PluginExecutionKind::Process) {
      for (const auto& [key, env] : execution->environments) {
        if (trim(env.executable).empty()) continue;
        const fs::path binary = fs::weakly_canonical(
            from_utf8(staging) / from_utf8(env.executable), ec);
        if (!path_inside(root, binary)) {
          return "Plugin binary \"" + env.executable +
                 "\" escapes the plugin directory.";
        }
        if (!fs::exists(binary, ec)) {
          if (key == current_platform_key()) {
            return "Plugin is missing its \"" + key + "\" executable (\"" +
                   env.executable + "\").";
          }
          continue;
        }
        if (trim(env.sha256).empty()) continue;
        std::string actual;
        std::string hash_error;
        if (!sha256_file(to_utf8(binary), actual, hash_error)) {
          return "Could not hash \"" + env.executable + "\": " + hash_error;
        }
        if (lower_ascii(actual) != lower_ascii(trim(env.sha256))) {
          return "SHA-256 mismatch for \"" + env.executable + "\" (expected " +
                 trim(env.sha256) + ", got " + actual + ").";
        }
      }
      continue;
    }
    const std::string entry =
        execution->kind == PluginExecutionKind::Wasm ? execution->module
                                                     : execution->entrypoint;
    if (trim(entry).empty()) continue;
    const fs::path file =
        fs::weakly_canonical(from_utf8(staging) / from_utf8(entry), ec);
    if (!path_inside(root, file)) {
      return "Plugin entrypoint \"" + entry +
             "\" escapes the plugin directory.";
    }
    if (!fs::is_regular_file(file, ec)) {
      return "Plugin entrypoint not found: " + entry;
    }
  }
  return "";
}
std::string PluginInstaller::commit(const std::string& staging,
                                    const std::string& plugin_id) {
  std::error_code ec;
  const fs::path target = from_utf8(plugins_dir_) / from_utf8(plugin_id);
  const fs::path backup_root = from_utf8(plugins_dir_) / ".backup";
  fs::create_directories(backup_root, ec);
  const fs::path backup = backup_root / (plugin_id + "-" + unique_suffix());
  bool moved_old = false;
  if (fs::exists(target, ec)) {
    fs::rename(target, backup, ec);
    if (ec) return "Could not stage the existing install for replacement: " +
                   ec.message();
    moved_old = true;
  }
  fs::rename(from_utf8(staging), target, ec);
  if (ec) {
    if (moved_old) {
      std::error_code rollback_ec;
      fs::remove_all(target, rollback_ec);
      fs::rename(backup, target, rollback_ec);
      if (rollback_ec) {
        return "Swap failed (" + ec.message() + ") and rollback failed (" +
               rollback_ec.message() + "). Previous version preserved at " +
               to_utf8(backup) + ".";
      }
      log("[PLUGIN] Rolled back to previous version of \"" + plugin_id + "\".");
    }
    return "Could not activate the new plugin version: " + ec.message();
  }
  if (moved_old) fs::remove_all(backup, ec);
  return "";
}

void PluginInstaller::make_executable(const std::string& staging,
                                      const PluginManifest& manifest) {
#ifndef _WIN32
  for (const auto* execution : manifest.executions()) {
    if (execution->kind != PluginExecutionKind::Process) continue;
    for (const auto& [key, env] : execution->environments) {
      (void)key;
      if (trim(env.executable).empty()) continue;
      const fs::path binary = from_utf8(staging) / from_utf8(env.executable);
      if (fs::exists(binary)) ensure_executable(to_utf8(binary));
    }
  }
#else
  (void)staging;
  (void)manifest;
#endif
}
PluginExecutor::PluginExecutor(std::string plugins_dir)
    : plugins_dir_(std::move(plugins_dir)) {}

PluginRunResult PluginExecutor::run(
    const RegisteredConversion& conversion, const std::string& input_path,
    const std::string& output_path, const std::string& output_dir,
    const std::string& cue_path,
    const std::function<void(const std::string&)>& on_log,
    const std::function<void(double)>& on_progress) {
  const PluginManifest& manifest = conversion.manifest;
  const PluginExecution* execution = nullptr;
  if (!conversion.action_id.empty()) {
    const PluginAction* action = manifest.find_action(conversion.action_id);
    if (!action) {
      PluginRunResult result;
      result.error = "Plugin \"" + manifest.id + "\" has no action \"" +
                     conversion.action_id + "\".";
      return result;
    }
    execution = &action->execution;
  } else if (manifest.has_execution) {
    execution = &manifest.execution;
  }
  if (!execution) {
    PluginRunResult result;
    result.error = "Plugin \"" + manifest.id +
                   "\" has no execution for this conversion.";
    return result;
  }
  return run_execution(manifest.id, *execution, input_path, output_path,
                       output_dir, cue_path, {}, on_log, on_progress);
}

PluginRunResult PluginExecutor::run_action(
    const PluginManifest& manifest, const std::string& action_id,
    const PluginFieldValues& fields, const std::string& output_dir,
    const std::function<void(const std::string&)>& on_log,
    const std::function<void(double)>& on_progress) {
  const PluginAction* action = manifest.find_action(action_id);
  if (!action) {
    if (manifest.has_execution &&
        (action_id.empty() || action_id == "default")) {
      return run_execution(manifest.id, manifest.execution, "", "",
                           output_dir, "", fields, on_log, on_progress);
    }
    PluginRunResult result;
    result.error = "Plugin \"" + manifest.id + "\" has no action \"" +
                   action_id + "\".";
    return result;
  }
  return run_execution(manifest.id, action->execution, "", "", output_dir, "",
                       fields, on_log, on_progress);
}

PluginRunResult PluginExecutor::run_execution(
    const std::string& plugin_id, const PluginExecution& execution,
    const std::string& input_path, const std::string& output_path,
    const std::string& output_dir, const std::string& cue_path,
    const PluginFieldValues& fields,
    const std::function<void(const std::string&)>& on_log,
    const std::function<void(double)>& on_progress) {
  PluginRunResult result;
  result.output_path = output_path;
  std::error_code ec;
  const fs::path plugin_dir = from_utf8(plugins_dir_) / from_utf8(plugin_id);
  if (!fs::is_directory(plugin_dir, ec)) {
    result.error = "Plugin \"" + plugin_id + "\" is not installed.";
    return result;
  }

  std::string program;
  std::vector<std::string> argv;
  std::map<PluginArgKind, std::string> values;
  if (!input_path.empty()) values[PluginArgKind::Input] = to_utf8(fs::absolute(from_utf8(input_path)));
  if (!output_path.empty()) values[PluginArgKind::Output] = to_utf8(fs::absolute(from_utf8(output_path)));
  if (!output_dir.empty()) values[PluginArgKind::OutputDir] = to_utf8(fs::absolute(from_utf8(output_dir)));
  if (!input_path.empty()) values[PluginArgKind::InputName] = basename_path(input_path);
  if (!output_path.empty()) values[PluginArgKind::OutputName] = basename_path(output_path);
  if (!cue_path.empty()) values[PluginArgKind::Cue] = cue_path;

  if (execution.kind == PluginExecutionKind::Process) {
    const auto environment = execution.current_environment();
    if (!environment) {
      result.error = "Plugin \"" + plugin_id + "\" has no build for platform \"" +
                     current_platform_key() + "\".";
      return result;
    }
    const fs::path lexical =
        fs::weakly_canonical(plugin_dir / from_utf8(environment->executable), ec);
    if (ec || !path_inside(fs::weakly_canonical(plugin_dir, ec), lexical)) {
      result.error = "Plugin \"" + plugin_id + "\" executable path \"" +
                     environment->executable +
                     "\" escapes the plugin directory.";
      return result;
    }
    if (!fs::exists(lexical, ec)) {
      result.error = "Plugin \"" + plugin_id +
                     "\" executable not found: " + to_utf8(lexical);
      return result;
    }
    const fs::path real_root = fs::weakly_canonical(plugin_dir, ec);
    const fs::path real_executable = fs::weakly_canonical(lexical, ec);
    if (ec || !path_inside(real_root, real_executable)) {
      result.error = "Plugin \"" + plugin_id + "\" executable path \"" +
                     environment->executable +
                     "\" escapes the plugin directory.";
      return result;
    }
    if (!environment->sha256.empty()) {
      std::string actual;
      std::string hash_error;
      if (!sha256_file(to_utf8(real_executable), actual, hash_error)) {
        result.error = "Plugin \"" + plugin_id +
                       "\" executable could not be hashed: " + hash_error;
        return result;
      }
      if (lower_ascii(actual) != lower_ascii(trim(environment->sha256))) {
        result.error = "Plugin \"" + plugin_id +
                       "\" failed its integrity check (expected " +
                       trim(environment->sha256) + ", got " + actual + ").";
        return result;
      }
    }
    ensure_executable(to_utf8(real_executable));
    program = to_utf8(real_executable);
    values[PluginArgKind::Executable] = program;
  } else if (execution.is_script()) {
    const std::string runtime_name =
        execution.runtime.name.empty() ? (execution.kind == PluginExecutionKind::Python
                                              ? "python"
                                              : "node")
                                       : execution.runtime.name;
    std::string runtime_error;
    program = find_runtime(runtime_name, runtime_error);
    if (program.empty()) {
      result.error = "Plugin \"" + plugin_id + "\": " + runtime_error;
      return result;
    }
    const fs::path entry = fs::weakly_canonical(
        plugin_dir / from_utf8(execution.entrypoint), ec);
    if (ec || !path_inside(fs::weakly_canonical(plugin_dir, ec), entry)) {
      result.error = "Plugin \"" + plugin_id + "\" entrypoint \"" +
                     execution.entrypoint + "\" escapes the plugin directory.";
      return result;
    }
    if (!fs::is_regular_file(entry, ec)) {
      result.error = "Plugin \"" + plugin_id + "\" entrypoint not found: " +
                     to_utf8(entry);
      return result;
    }
    argv.push_back(to_utf8(entry));
  } else if (execution.kind == PluginExecutionKind::Wasm) {
    result.error = "Plugin \"" + plugin_id +
                   "\" uses WebAssembly execution, which this build cannot run.";
    return result;
  } else {
    result.error = "Plugin \"" + plugin_id + "\" uses unsupported execution kind \"" +
                   plugin_execution_kind_name(execution.kind) + "\".";
    return result;
  }

  for (const auto& arg : execution.args) {
    if (arg.kind == PluginArgKind::Executable) continue;
    if (arg.kind == PluginArgKind::Field ||
        arg.kind == PluginArgKind::FieldList) {
      const auto it = fields.find(arg.field);
      if (it == fields.end() || it->second.empty()) {
        result.error = "Plugin \"" + plugin_id + "\" requires UI field \"" +
                       arg.field + "\" for action argument \"" +
                       plugin_arg_kind_name(arg.kind) + "\".";
        return result;
      }
      if (arg.kind == PluginArgKind::Field && it->second.size() != 1) {
        result.error = "Plugin \"" + plugin_id + "\" field \"" + arg.field +
                       "\" must contain exactly one value.";
        return result;
      }
      for (const auto& value : it->second) argv.push_back(value);
      continue;
    }
    const auto resolved = arg.resolve(values);
    if (!resolved) {
      result.error = "Plugin \"" + plugin_id + "\" argument \"" +
                     plugin_arg_kind_name(arg.kind) +
                     "\" could not be resolved for this job.";
      return result;
    }
    argv.push_back(*resolved);
  }

  if (on_progress) on_progress(0.0);
  if (on_log) {
    std::string command = "  cmd: " + basename_path(program);
    for (const auto& value : argv) command += " " + value;
    on_log(command);
  }

  std::string last_line;
  std::atomic<bool> stop{false};
  std::atomic<bool> timed_out{false};
  std::thread watchdog;
  const int timeout_seconds =
      execution.timeout_seconds > 0 ? execution.timeout_seconds
                                    : execution.limits.wall_clock_seconds;
  if (timeout_seconds > 0) {
    const auto timeout = std::chrono::seconds(timeout_seconds);
    watchdog = std::thread([&, timeout]() {
      const auto deadline = std::chrono::steady_clock::now() + timeout;
      while (!stop.load()) {
        if (std::chrono::steady_clock::now() >= deadline) {
          timed_out.store(true);
          stop.store(true);
          break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
      }
    });
  }
  const ProcessResult process = run_process(
      program, argv,
      [&](const std::string& line, bool) {
        const std::string trimmed = trim_right(line);
        if (trimmed.empty()) return;
        last_line = trimmed;
        if (on_log) on_log("  " + trimmed);
      },
      &stop, to_utf8(plugin_dir));
  stop.store(true);
  if (watchdog.joinable()) watchdog.join();

  result.exit_code = process.exit_code;
  if (timed_out.load()) {
    result.error = "Plugin \"" + plugin_id + "\" timed out after " +
                   std::to_string(timeout_seconds) + "s.";
    return result;
  }
  if (!process.started) {
    result.error = "Plugin launch failed: " + process.error;
    return result;
  }
  const bool success = std::find(execution.success_exit_codes.begin(),
                                 execution.success_exit_codes.end(),
                                 process.exit_code) !=
                       execution.success_exit_codes.end();
  if (!success) {
    const std::string details = !process.stderr_tail.empty()
                                    ? trim(process.stderr_tail)
                                    : (last_line.empty() ? "no output" : last_line);
    result.error = "Plugin \"" + plugin_id + "\" exited with code " +
                   std::to_string(process.exit_code) + ": " + details;
    return result;
  }
  if (on_progress) on_progress(100.0);
  result.success = true;
  return result;
}
PluginManager& PluginManager::instance() {
  static PluginManager manager;
  return manager;
}

void PluginManager::set_custom_plugins_dir(const std::string& dir) {
  custom_plugins_dir_ = dir;
}

void PluginManager::clear_custom_plugins_dir() { custom_plugins_dir_.reset(); }

void PluginManager::set_core_version_override(
    const std::optional<SemVer>& version) {
  core_version_override_ = version;
}

std::string PluginManager::plugins_dir() const {
  if (custom_plugins_dir_ && !custom_plugins_dir_->empty()) {
    return *custom_plugins_dir_;
  }
#ifdef _WIN32
  const char* appdata = std::getenv("APPDATA");
  if (appdata && *appdata) {
    return (from_utf8(appdata) / "OpenROM" / "plugins").string();
  }
  const char* profile = std::getenv("USERPROFILE");
  if (profile && *profile) {
    return (from_utf8(profile) / "AppData" / "Roaming" / "OpenROM" / "plugins")
        .string();
  }
#else
  const char* home = std::getenv("HOME");
  if (!home) home = std::getenv("USERPROFILE");
  if (home && *home) {
    const fs::path share_parent = from_utf8(home) / ".local" / "share";
    const fs::path share = share_parent / "openrom" / "plugins";
    std::error_code ec;
    if (fs::exists(share_parent, ec) || fs::exists(share, ec)) {
      return to_utf8(share);
    }
    return to_utf8(from_utf8(home) / ".openrom" / "plugins");
  }
#endif
  return to_utf8(fs::current_path() / "plugins");
}

SemVer PluginManager::core_version() const {
  if (core_version_override_) return *core_version_override_;
  return SemVer::try_parse_loose(read_app_version()).value_or(SemVer{});
}

void PluginManager::load_installed_plugins() {
  PluginRegistry::instance().clear();
  std::error_code ec;
  const fs::path root = from_utf8(plugins_dir());
  if (!fs::is_directory(root, ec)) return;
  std::vector<fs::path> entries;
  for (const auto& entry : fs::directory_iterator(root, ec)) {
    if (ec) break;
    if (entry.is_directory(ec)) entries.push_back(entry.path());
  }
  std::sort(entries.begin(), entries.end());
  for (const auto& entry : entries) {
    const std::string name = entry.filename().string();
    if (!name.empty() && name[0] == '.') continue;
    const fs::path manifest_path = find_plugin_manifest(entry);
    if (manifest_path.empty()) continue;
    try {
      PluginManifest manifest = PluginManifest::from_json(
          nlohmann::json::parse(read_text_file(to_utf8(manifest_path))));
      std::string ui_error;
      if (!manifest.load_ui_from_directory(to_utf8(entry), ui_error)) {
        log_message("[PLUGIN WARN] Invalid plugin UI in " + to_utf8(entry) +
                    ": " + ui_error);
        continue;
      }
      const auto errors = manifest.validate();
      if (!errors.empty()) {
        log_message("[PLUGIN WARN] Invalid manifest in " + to_utf8(entry) +
                    ": " + join(errors, ", "));
        continue;
      }
      if (manifest.min_core_version && core_version() < *manifest.min_core_version) {
        log_message("[PLUGIN WARN] Skipping " + manifest.id +
                    ": requires core >= " +
                    manifest.min_core_version->to_string() + " (this build is " +
                    core_version().to_string() + ").");
        continue;
      }
      PluginRegistry::instance().register_plugin(manifest);
      log_message("[PLUGIN] Loaded plugin: " + manifest.name + " (" +
                  manifest.id + ") v" + manifest.version.to_string());
    } catch (const std::exception& e) {
      log_message("[PLUGIN ERROR] Failed to load plugin in " + to_utf8(entry) +
                  ": " + e.what());
    }
  }
}

PluginInstallResult PluginManager::install_plugin_detailed(
    const std::string& archive_path, const std::string& expected_sha256,
    const std::string& expected_id, std::optional<SemVer> expected_version) {
  std::error_code ec;
  fs::create_directories(from_utf8(plugins_dir()), ec);
  PluginInstaller installer(plugins_dir(), core_version(), {},
                            [](const std::string& message) { log_message(message); });
  PluginInstallResult result = installer.install_from_archive(
      archive_path, expected_sha256, expected_id, expected_version);
  if (result.success) load_installed_plugins();
  else log_message("[PLUGIN ERROR] Installation refused: " + result.error);
  return result;
}

bool PluginManager::install_plugin(const std::string& archive_path,
                                   const std::string& expected_sha256,
                                   const std::string& expected_id,
                                   std::optional<SemVer> expected_version) {
  return install_plugin_detailed(archive_path, expected_sha256, expected_id,
                                 expected_version)
      .success;
}

bool PluginManager::uninstall_plugin(const std::string& plugin_id) {
  static const std::regex id_pattern(R"(^[a-z0-9_-]+$)");
  if (!std::regex_match(plugin_id, id_pattern)) {
    log_message("[PLUGIN ERROR] Refusing to uninstall unsafe id \"" + plugin_id +
                "\".");
    return false;
  }
  std::error_code ec;
  const fs::path target = from_utf8(plugins_dir()) / from_utf8(plugin_id);
  if (!fs::exists(target, ec)) {
    log_message("[PLUGIN WARN] Cannot uninstall: directory not found for ID \"" +
                plugin_id + "\"");
    return false;
  }
  fs::remove_all(target, ec);
  if (ec) {
    log_message("[PLUGIN ERROR] Failed to uninstall \"" + plugin_id + "\": " +
                ec.message());
    return false;
  }
  PluginRegistry::instance().unregister_plugin(plugin_id);
  log_message("[PLUGIN] Uninstalled plugin \"" + plugin_id + "\"");
  return true;
}

PluginExecutor PluginManager::executor() const { return PluginExecutor(plugins_dir()); }

const std::vector<PluginManifest>& PluginManager::installed_plugins() const {
  return PluginRegistry::instance().active_plugins();
}

nlohmann::json PluginValidationResult::to_json() const {
  nlohmann::json json{{"valid", success}, {"errors", errors},
                      {"warnings", warnings}};
  if (manifest) json["manifest"] = manifest->to_json();
  return json;
}

std::optional<std::string> platform_key_from_executable(
    const std::string& rel_path) {
  std::string normalized = rel_path;
  std::replace(normalized.begin(), normalized.end(), '\\', '/');
  std::vector<std::string> parts;
  std::stringstream stream(normalized);
  std::string part;
  while (std::getline(stream, part, '/')) parts.push_back(part);
  if (parts.size() < 4 || parts[0] != "bin") return std::nullopt;
  const std::string os = lower_ascii(parts[1]);
  const std::string arch = lower_ascii(parts[2]);
  std::string os_key;
  if (os == "windows" || os == "win") os_key = "windows";
  else if (os == "linux") os_key = "linux";
  else if (os == "macos" || os == "darwin" || os == "osx") os_key = "macos";
  else return std::nullopt;
  std::string arch_key;
  if (arch == "x86_64" || arch == "x64" || arch == "amd64") arch_key = "x64";
  else if (arch == "arm64" || arch == "aarch64") arch_key = "arm64";
  else return std::nullopt;
  return os_key + "_" + arch_key;
}

OrplugBuilder::OrplugBuilder(SemVer core_version, LogCallback log)
    : core_version_(std::move(core_version)), log_(std::move(log)) {}

void OrplugBuilder::log(const std::string& message) {
  if (log_) log_(message);
}


namespace {

void check_semver(const nlohmann::json& raw, std::vector<std::string>& errors) {
  if (!SemVer::try_parse(jstr(raw, "version"))) {
    errors.push_back(
        "Plugin \"version\" must be a valid SemVer (e.g. \"1.2.0\"), got \"" +
        jstr(raw, "version") + "\".");
  }
  if (!SemVer::try_parse_loose(jstr(raw, "minCoreVersion"))) {
    errors.push_back(
        "Plugin \"minCoreVersion\" must be a valid SemVer (e.g. \"3.9.0\").");
  }
}

bool zip_directory(const fs::path& source, const fs::path& out,
                   std::string& error) {
  std::vector<ZipEntry> entries;
  std::error_code ec;
  std::vector<fs::path> files;
  for (const auto& item : fs::recursive_directory_iterator(source, ec)) {
    if (ec) break;
    if (item.is_regular_file(ec)) files.push_back(item.path());
  }
  std::sort(files.begin(), files.end());
  const std::string out_text = to_utf8(fs::weakly_canonical(out, ec));
  for (const auto& file : files) {
    if (to_utf8(fs::weakly_canonical(file, ec)) == out_text) continue;
    if (file.filename().string().rfind('.', 0) == 0) continue;
    std::ifstream in(file, std::ios::binary);
    if (!in) {
      error = "Could not read " + to_utf8(file);
      return false;
    }
    ZipEntry entry;
    entry.name = relative_posix(source, file);
    entry.data.assign(std::istreambuf_iterator<char>(in),
                      std::istreambuf_iterator<char>());
    entries.push_back(std::move(entry));
  }
  return zip_create(to_utf8(out), entries, error);
}

}  // namespace

PluginBuildResult OrplugBuilder::init(const std::string& target_dir,
                                      const std::string& name,
                                      const std::string& id,
                                      const std::string& category) {
  PluginBuildResult result;
  std::error_code ec;
  const fs::path target = from_utf8(target_dir);
  const fs::path manifest_path = target / "plugin.json";
  if (fs::exists(manifest_path, ec)) {
    result.error = "A \"plugin.json\" already exists in the target directory.";
    return result;
  }

  std::string slug_source = !id.empty() ? id
                             : !name.empty() ? name
                                             : target.filename().string();
  const std::string slug = slugify(slug_source);
  const std::string display_name =
      !name.empty() ? trim(name) : title_case(slug);
  static const std::regex id_pattern(R"(^[a-z0-9_-]+$)");
  if (!std::regex_match(slug, id_pattern)) {
    result.error = "Invalid plugin id \"" + slug +
                   "\": must match ^[a-z0-9_-]+$.";
    return result;
  }
  std::string resolved_category = "Patchers";
  for (const auto& item : store_categories()) {
    if (item == category) resolved_category = item;
  }
  const std::string min_core = std::to_string(core_version_.major) + "." +
                               std::to_string(core_version_.minor) + ".0";

  nlohmann::json manifest = {
      {"schemaVersion", 2},
      {"id", slug},
      {"name", display_name},
      {"version", "1.0.0"},
      {"minCoreVersion", min_core},
      {"publisher",
       {{"id", "your-publisher-id"}, {"name", "Your Publisher Name"}}},
      {"category", resolved_category},
      {"description", "Short description of the plugin."},
      {"routes", nlohmann::json::array({{{"from", "ISO"}, {"to", "MYFMT"}}})},
      {"execution",
       {{"kind", "process"},
        {"environments",
         {{"windows_x64",
           {{"executable", "bin/windows/x86_64/" + slug + ".exe"},
            {"sha256", ""}}},
          {"linux_x64",
           {{"executable", "bin/linux/x86_64/" + slug}, {"sha256", ""}}},
          {"macos_arm64",
           {{"executable", "bin/macos/arm64/" + slug}, {"sha256", ""}}}}},
        {"args",
         nlohmann::json::array({{{"kind", "executable"}},
                                {{"kind", "literal"}, {"value", "convert"}},
                                {{"kind", "input"}},
                                {{"kind", "literal"}, {"value", "--output"}},
                                {{"kind", "output"}}})}}},
      {"extensions",
       nlohmann::json::array({{{"ext", ".myfmt"},
                               {"format", "MYFMT"},
                               {"platform", "Custom"},
                               {"color", "#7a8a9a"}}})}};

  fs::create_directories(target, ec);
  if (!write_text_file(to_utf8(manifest_path), manifest.dump(2) + "\n")) {
    result.error = "Failed to scaffold plugin: could not write plugin.json.";
    return result;
  }
  write_text_file(
      to_utf8(target / "README.md"),
      "# " + display_name +
          "\n\nA plugin for OpenROM.\n\n## Building\n\n1. Place your native binaries under `bin/<os>/<arch>/`.\n2. Run `openrom --plugin-pack .` to hash the binaries and build the `.orplug` archive.\n3. Run `openrom --plugin-validate .` to check the manifest.\n");
  write_text_file(
      to_utf8(target / "LICENSE"),
      display_name +
          " — OpenROM plugin\nCopyright (C) 2026\n\nThis program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.\n");
  const std::vector<uint8_t> png = {
      0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00,
      0x0D, 0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
      0x00, 0x01, 0x08, 0x06, 0x00, 0x00, 0x00, 0x1F, 0x15, 0xC4, 0x89,
      0x00, 0x00, 0x00, 0x0A, 0x49, 0x44, 0x41, 0x54, 0x78, 0x9C, 0x63,
      0x00, 0x01, 0x00, 0x00, 0x05, 0x00, 0x01, 0x0D, 0x0A, 0x2D, 0xB4,
      0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60,
      0x82};
  {
    std::ofstream out(target / "icon.png", std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char*>(png.data()),
              static_cast<std::streamsize>(png.size()));
  }
  for (const auto& bin : {"bin/windows/x86_64", "bin/linux/x86_64",
                          "bin/macos/arm64"}) {
    fs::create_directories(target / bin, ec);
  }

  log("[ORPLUG] Scaffolded plugin \"" + slug + "\" in " + target_dir);
  result.success = true;
  result.output_path = target_dir;
  result.manifest = PluginManifest::from_json(manifest);
  result.warnings.push_back(
      "Add your native binaries under bin/<os>/<arch>/ then run `--plugin-pack` to compute their SHA-256 hashes.");
  return result;
}

PluginValidationResult OrplugBuilder::validate(const std::string& path) {
  std::error_code ec;
  if (!fs::exists(from_utf8(path), ec)) {
    PluginValidationResult result;
    result.errors.push_back("Path not found: " + path);
    return result;
  }
  if (fs::is_directory(from_utf8(path), ec)) return validate_directory(path);
  return validate_archive(path);
}

PluginValidationResult OrplugBuilder::validate_directory(
    const std::string& dir) {
  PluginValidationResult result;
  const fs::path manifest_path = find_plugin_manifest(from_utf8(dir));
  std::error_code ec;
  if (manifest_path.empty()) {
    result.errors.push_back(
        "Missing \"plugin.json\" or \"<id>.plugin.json\" in the plugin directory.");
    return result;
  }
  nlohmann::json raw;
  PluginManifest manifest;
  try {
    raw = nlohmann::json::parse(read_text_file(to_utf8(manifest_path)));
    manifest = PluginManifest::from_json(raw);
  } catch (const std::exception& e) {
    result.errors.push_back(std::string("Malformed \"plugin.json\": ") + e.what());
    return result;
  }
  std::string ui_error;
  if (!manifest.load_ui_from_directory(dir, ui_error)) {
    result.errors.push_back(ui_error);
  }
  for (const auto& error : manifest.validate()) {
    if (error.find("missing a \"sha256\"") != std::string::npos) {
      result.warnings.push_back(error);
    } else {
      result.errors.push_back(error);
    }
  }
  check_semver(raw, result.errors);

  const fs::path root = fs::weakly_canonical(from_utf8(dir), ec);
  for (const auto* execution : manifest.executions()) {
    if (execution->kind == PluginExecutionKind::Process) {
      for (const auto& [key, env] : execution->environments) {
        if (trim(env.executable).empty()) continue;
        const fs::path binary =
            fs::weakly_canonical(from_utf8(dir) / from_utf8(env.executable), ec);
        if (!path_inside(root, binary)) {
          result.errors.push_back("Executable \"" + env.executable +
                                  "\" escapes the plugin folder.");
          continue;
        }
        if (!fs::exists(binary, ec)) {
          result.warnings.push_back("No binary found for \"" + key + "\" (\"" +
                                    env.executable +
                                    "\"); build it before packing.");
          continue;
        }
        if (trim(env.sha256).empty()) {
          result.warnings.push_back("Missing \"sha256\" for \"" + key +
                                    "\"; run `--plugin-pack` to generate it.");
        } else {
          std::string actual;
          std::string error;
          if (!sha256_file(to_utf8(binary), actual, error)) {
            result.errors.push_back("Could not hash \"" + env.executable +
                                    "\": " + error);
          } else if (lower_ascii(actual) != lower_ascii(trim(env.sha256))) {
            result.errors.push_back("SHA-256 mismatch for \"" + key +
                                    "\" (\"" + env.executable +
                                    "\"): expected " + trim(env.sha256) +
                                    ", got " + actual + ".");
          }
        }
      }
      continue;
    }
    const std::string entry =
        execution->kind == PluginExecutionKind::Wasm ? execution->module
                                                     : execution->entrypoint;
    if (entry.empty()) continue;
    const fs::path file =
        fs::weakly_canonical(from_utf8(dir) / from_utf8(entry), ec);
    if (!path_inside(root, file) || !fs::is_regular_file(file, ec)) {
      result.errors.push_back("Plugin entrypoint \"" + entry +
                              "\" is missing or escapes the plugin folder.");
    }
  }
  result.success = result.errors.empty();
  result.manifest = manifest;
  return result;
}

PluginValidationResult OrplugBuilder::validate_archive(
    const std::string& archive) {
  PluginValidationResult result;
  std::vector<ZipEntry> entries;
  std::string error;
  if (!zip_list(archive, entries, error)) {
    result.errors.push_back("Not a valid .orplug (ZIP) archive: " + error);
    return result;
  }
  std::map<std::string, const ZipEntry*> files;
  for (const auto& entry : entries) {
    if (entry.is_symlink) {
      result.errors.push_back(
          "Archive contains a symbolic link (\"" + entry.name + "\").");
      continue;
    }
    if (!is_safe_zip_path(entry.name)) {
      result.errors.push_back(
          "Zip-Slip: entry escapes the plugin directory (\"" + entry.name +
          "\").");
      continue;
    }
    if (!entry.is_dir) files[entry.name] = &entry;
  }
  const auto manifest_it = files.find("plugin.json");
  if (manifest_it == files.end()) {
    result.errors.push_back(
        "Archive does not contain a \"plugin.json\" manifest.");
    return result;
  }
  nlohmann::json raw;
  PluginManifest manifest;
  try {
    raw = nlohmann::json::parse(std::string(
        reinterpret_cast<const char*>(manifest_it->second->data.data()),
        manifest_it->second->data.size()));
    manifest = PluginManifest::from_json(raw);
  } catch (const std::exception& e) {
    result.errors.push_back(std::string("Malformed \"plugin.json\": ") + e.what());
    return result;
  }
  if (!manifest.ui_file.empty() && !manifest.ui) {
    std::string normalized = manifest.ui_file;
    std::replace(normalized.begin(), normalized.end(), '\\', '/');
    const auto it = files.find(normalized);
    if (it == files.end()) {
      result.errors.push_back("Archive has no UI sidecar \"" +
                              manifest.ui_file + "\".");
    } else {
      try {
        std::string ui_error;
        const nlohmann::json ui_raw = nlohmann::json::parse(std::string(
            reinterpret_cast<const char*>(it->second->data.data()),
            it->second->data.size()));
        if (!manifest.load_ui_from_json(ui_raw, ui_error)) {
          result.errors.push_back(ui_error);
        }
      } catch (const std::exception& e) {
        result.errors.push_back(std::string("Malformed UI sidecar: ") +
                                e.what());
      }
    }
  }
  for (const auto& item : manifest.validate()) {
    if (item.find("missing a \"sha256\"") != std::string::npos) {
      result.warnings.push_back(item);
    } else {
      result.errors.push_back(item);
    }
  }
  check_semver(raw, result.errors);

  for (const auto* execution : manifest.executions()) {
    if (execution->kind == PluginExecutionKind::Process) {
      for (const auto& [key, env] : execution->environments) {
        if (trim(env.executable).empty()) continue;
        std::string normalized = env.executable;
        std::replace(normalized.begin(), normalized.end(), '\\', '/');
        const auto it = files.find(normalized);
        if (it == files.end()) {
          result.warnings.push_back("Archive has no binary for \"" + key +
                                    "\" (\"" + env.executable + "\").");
          continue;
        }
        if (trim(env.sha256).empty()) {
          result.warnings.push_back("Missing \"sha256\" for \"" + key +
                                    "\".");
          continue;
        }
        const std::string actual = sha256_bytes(it->second->data);
        if (lower_ascii(actual) != lower_ascii(trim(env.sha256))) {
          result.errors.push_back("SHA-256 mismatch for \"" + key + "\" (\"" +
                                  env.executable + "\"): expected " +
                                  trim(env.sha256) + ", got " + actual + ".");
        }
      }
      continue;
    }
    const std::string entry =
        execution->kind == PluginExecutionKind::Wasm ? execution->module
                                                     : execution->entrypoint;
    if (entry.empty()) continue;
    std::string normalized = entry;
    std::replace(normalized.begin(), normalized.end(), '\\', '/');
    if (files.find(normalized) == files.end()) {
      result.errors.push_back("Archive has no entrypoint \"" + entry + "\".");
    }
  }
  result.success = result.errors.empty();
  result.manifest = manifest;
  return result;
}

PluginBuildResult OrplugBuilder::pack(const std::string& source_dir,
                                      const std::string& output_path) {
  PluginBuildResult result;
  std::error_code ec;
  const fs::path dir = from_utf8(source_dir);
  if (!fs::is_directory(dir, ec)) {
    result.error = "Plugin folder not found: " + source_dir;
    return result;
  }
  const fs::path manifest_file = find_plugin_manifest(dir);
  if (manifest_file.empty()) {
    result.error =
        "Missing \"plugin.json\" or \"<id>.plugin.json\" in the plugin folder.";
    return result;
  }
  nlohmann::json raw;
  try {
    raw = nlohmann::json::parse(read_text_file(to_utf8(manifest_file)));
  } catch (const std::exception& e) {
    result.error = std::string("Malformed \"plugin.json\": ") + e.what();
    return result;
  }
  std::vector<nlohmann::json*> executions;
  if (raw.contains("execution") && raw["execution"].is_object()) {
    executions.push_back(&raw["execution"]);
  }
  if (raw.contains("actions") && raw["actions"].is_array()) {
    for (auto& action : raw["actions"]) {
      if (action.is_object() && action.contains("execution") &&
          action["execution"].is_object()) {
        executions.push_back(&action["execution"]);
      }
    }
  }
  if (executions.empty()) {
    result.error =
        "Manifest has no \"execution\" or action execution block to inject binaries into.";
    return result;
  }

  const fs::path bin_dir = dir / "bin";
  std::vector<fs::path> files;
  if (fs::exists(bin_dir, ec)) {
    for (const auto& item : fs::recursive_directory_iterator(bin_dir, ec)) {
      if (ec) break;
      if (item.is_regular_file(ec)) files.push_back(item.path());
    }
    std::sort(files.begin(), files.end());
  } else {
    result.warnings.push_back("No \"bin/\" directory found; no executables were hashed.");
  }

  for (auto* execution : executions) {
    const std::string kind = jstr(*execution, "kind", "process");
    if (kind != "process") continue;
    if (!execution->contains("environments") ||
        !(*execution)["environments"].is_object()) {
      (*execution)["environments"] = nlohmann::json::object();
    }
    nlohmann::json& environments = (*execution)["environments"];
    if (!environments.empty()) {
      for (auto it = environments.begin(); it != environments.end();) {
        if (!it->is_object()) {
          it = environments.erase(it);
          continue;
        }
        const std::string rel = jstr(*it, "executable");
        if (trim(rel).empty()) {
          ++it;
          continue;
        }
        const fs::path candidate = dir / from_utf8(rel);
        if (!fs::exists(candidate, ec)) {
          result.warnings.push_back("Skipped \"" + it.key() +
                                    "\": no binary built at \"" + rel + "\".");
          it = environments.erase(it);
          continue;
        }
        std::string digest;
        std::string hash_error;
        if (!sha256_file(to_utf8(candidate), digest, hash_error)) {
          result.warnings.push_back("Could not hash \"" + rel + "\": " +
                                    hash_error);
          ++it;
          continue;
        }
        (*it)["sha256"] = digest;
        log("[ORPLUG] " + it.key() + " -> " + rel + " (" + digest + ")");
        ++it;
      }
      continue;
    }
    for (const auto& file : files) {
      const std::string rel = relative_posix(dir, file);
      const auto platform = platform_key_from_executable(rel);
      if (!platform) {
        result.warnings.push_back("Skipped \"" + rel +
                                  "\": expected bin/<os>/<arch>/<tool> layout.");
        continue;
      }
      std::string digest;
      std::string hash_error;
      if (!sha256_file(to_utf8(file), digest, hash_error)) {
        result.warnings.push_back("Could not hash \"" + rel + "\": " + hash_error);
        continue;
      }
      environments[*platform] = {{"executable", rel}, {"sha256", digest}};
      log("[ORPLUG] " + *platform + " -> " + rel + " (" + digest + ")");
    }
  }

  if (!write_text_file(to_utf8(manifest_file), raw.dump(2) + "\n")) {
    result.error = "Could not write \"plugin.json\".";
    return result;
  }

  PluginManifest manifest;
  try {
    manifest = PluginManifest::from_json(raw);
  } catch (const std::exception& e) {
    result.error = std::string("Manifest parse failed: ") + e.what();
    return result;
  }
  std::vector<std::string> errors = manifest.validate();
  check_semver(raw, errors);
  if (!errors.empty()) {
    result.error = "Manifest validation failed: " + join(errors, "; ");
    result.manifest = manifest;
    return result;
  }

  const std::string default_name =
      manifest.id + "-" + manifest.version.to_string() + ".orplug";
  fs::path out = output_path.empty()
                     ? fs::absolute(dir, ec).parent_path() / default_name
                     : from_utf8(output_path);
  fs::create_directories(out.parent_path(), ec);
  std::string zip_error;
  if (!zip_directory(dir, out, zip_error)) {
    result.error = "Packaging failed: " + zip_error;
    return result;
  }

  std::vector<uint8_t> archive_bytes;
  {
    std::ifstream in(out, std::ios::binary);
    archive_bytes.assign(std::istreambuf_iterator<char>(in),
                         std::istreambuf_iterator<char>());
  }
  const std::string archive_sha = sha256_bytes(archive_bytes);
  result.success = true;
  result.output_path = to_utf8(out);
  result.archive_sha256 = archive_sha;
  result.archive_size = static_cast<int64_t>(archive_bytes.size());
  result.manifest = manifest;
  result.marketplace_entry =
      marketplace_entry(manifest, archive_sha, result.archive_size);
  log("[ORPLUG] Packed " + manifest.id + " v" + manifest.version.to_string() +
      " -> " + to_utf8(out));
  return result;
}

nlohmann::json OrplugBuilder::marketplace_entry(
    const PluginManifest& manifest, const std::string& sha256_hex,
    int64_t size) const {
  nlohmann::json artifacts = nlohmann::json::object();
  const std::string url =
      "https://downloads.sourceforge.net/project/openrom-plugins/" +
      manifest.publisher.id + "/" + manifest.id + "/" +
      manifest.version.to_string() + "/" + manifest.id + "-" +
      manifest.version.to_string() + ".orplug";
  std::set<std::string> platforms;
  for (const auto* execution : manifest.executions()) {
    if (execution->kind != PluginExecutionKind::Process) continue;
    for (const auto& [key, env] : execution->environments) {
      (void)env;
      artifacts[key] = {{"url", url}, {"sha256", sha256_hex}, {"size", size}};
      const std::string os = key.substr(0, key.find('_'));
      if (os == "windows") platforms.insert("Windows");
      else if (os == "linux") platforms.insert("Linux");
      else if (os == "macos") platforms.insert("macOS");
    }
  }
  nlohmann::json platform_list = nlohmann::json::array();
  for (const auto& label : {"Windows", "Linux", "macOS"}) {
    if (platforms.count(label)) platform_list.push_back(label);
  }
  nlohmann::json routes = nlohmann::json::array();
  for (const auto& route : manifest.routes) routes.push_back(route.key());
  for (const auto& action : manifest.actions) {
    for (const auto& route : action.routes) routes.push_back(route.key());
  }
  return {{"id", manifest.id},
          {"name", manifest.name},
          {"version", manifest.version.to_string()},
          {"minCoreVersion",
           manifest.min_core_version ? manifest.min_core_version->to_string() : ""},
          {"publisherId", manifest.publisher.id},
          {"publisherName", manifest.publisher.name},
          {"publisherVerified", manifest.publisher.verified},
          {"category", manifest.category},
          {"description", manifest.description},
          {"routes", routes},
          {"platforms", platform_list},
          {"downloadUrl", artifacts.empty() ? "" : url},
          {"sha256", sha256_hex},
          {"downloads", 0}};
}
}  // namespace openrom
