#include "tools.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>

#include "common.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#else
#include <unistd.h>
#endif

namespace openrom {
namespace {

namespace fs = std::filesystem;

std::string env(const char* name) {
  const char* value = std::getenv(name);
  return value ? std::string(value) : std::string();
}

std::string executable_dir() {
#ifdef _WIN32
  wchar_t buffer[32768];
  const DWORD length = GetModuleFileNameW(nullptr, buffer, 32768);
  if (length == 0) return {};
  const fs::path path(buffer);
  return to_utf8(path.parent_path());
#elif defined(__APPLE__)
  uint32_t size = 0;
  _NSGetExecutablePath(nullptr, &size);
  std::string buffer(size, '\0');
  if (_NSGetExecutablePath(buffer.data(), &size) != 0) return {};
  return fs::path(buffer).parent_path().string();
#else
  std::error_code ec;
  const fs::path path = fs::read_symlink("/proc/self/exe", ec);
  if (ec) return {};
  return path.parent_path().string();
#endif
}

std::string platform_folder() {
#ifdef _WIN32
  return "windows";
#elif defined(__APPLE__)
  return "macos";
#else
  return "linux";
#endif
}

std::string arch_folder() {
#if defined(__aarch64__) || defined(_M_ARM64) || defined(__arm64__)
  return "arm64";
#else
  return "x86_64";
#endif
}

std::string config_file_path() {
#ifdef _WIN32
  const std::string base = !env("APPDATA").empty() ? env("APPDATA") : env("USERPROFILE");
  return to_utf8(from_utf8(base) / "OpenROM" / "config.json");
#elif defined(__APPLE__)
  return to_utf8(from_utf8(env("HOME")) / "Library" / "Application Support" /
                 "OpenROM" / "config.json");
#else
  const std::string xdg = env("XDG_CONFIG_HOME");
  const fs::path base = !xdg.empty() ? fs::path(xdg) : fs::path(env("HOME")) / ".config";
  return to_utf8(base / "openrom" / "config.json");
#endif
}

}  // namespace

ToolResolver::ToolResolver()
    : executable_dir_(executable_dir()), config_path_(config_file_path()) {}

void ToolResolver::set_override(const std::string& tool, const std::string& path) {
  for (auto& entry : overrides_) {
    if (entry.first == tool) {
      entry.second = path;
      return;
    }
  }
  overrides_.push_back({tool, path});
}

bool ToolResolver::is_x86_64() {
#if defined(__x86_64__) || defined(_M_X64)
  return true;
#else
  return false;
#endif
}

std::string ToolResolver::env_value(const std::string& tool) const {
  std::string key = "OPENROM_" + upper_ascii(tool);
  std::replace(key.begin(), key.end(), '-', '_');
  std::replace(key.begin(), key.end(), '.', '_');
  return env(key.c_str());
}

std::string ToolResolver::config_value(const std::string& tool) const {
  std::ifstream in(from_utf8(config_path_));
  if (!in) return {};
  std::ostringstream buffer;
  buffer << in.rdbuf();
  const std::string text = buffer.str();
  const std::regex pattern("\"" + tool + "\"\\s*:\\s*\"([^\"]*)\"");
  std::smatch match;
  if (std::regex_search(text, match, pattern)) return match[1].str();
  return {};
}

std::string ToolResolver::bundled_path(const std::string& tool) const {
  const std::string platform = platform_folder();
  const std::string arch = arch_folder();
#ifdef _WIN32
  const std::string name = tool + ".exe";
#else
  const std::string name = tool;
#endif
  std::vector<fs::path> bases;
  if (!executable_dir_.empty()) bases.push_back(from_utf8(executable_dir_));
  std::error_code ec;
  fs::path current = fs::current_path(ec);
  if (!ec) {
    for (int i = 0; i < 3 && !current.empty(); ++i) {
      bases.push_back(current);
      if (!current.has_parent_path() || current.parent_path() == current) break;
      current = current.parent_path();
    }
  }
  for (const auto& base : bases) {
    const fs::path candidates[] = {
        base / "assets" / platform / arch / name,
        base / "assets" / platform / name,
        base / "assets" / name,
    };
    for (const auto& candidate : candidates) {
      if (fs::is_regular_file(candidate, ec)) return to_utf8(candidate);
    }
  }
  return {};
}

std::string ToolResolver::path_lookup(const std::string& name) const {
  const std::string path = !env("PATH").empty() ? env("PATH") : env("Path");
#ifdef _WIN32
  const char separator = ';';
#else
  const char separator = ':';
#endif
  std::stringstream stream(path);
  std::string directory;
  while (std::getline(stream, directory, separator)) {
    if (directory.empty()) continue;
    std::error_code ec;
    const fs::path candidate = from_utf8(directory) / name;
    if (fs::is_regular_file(candidate, ec)) return to_utf8(candidate);
#ifdef _WIN32
    const fs::path exe = from_utf8(directory) / (name + ".exe");
    if (fs::is_regular_file(exe, ec)) return to_utf8(exe);
#endif
  }
  return {};
}

std::string ToolResolver::find(const std::string& tool) const {
  for (const auto& entry : overrides_) {
    if (entry.first == tool && !entry.second.empty()) return entry.second;
  }
  const std::string from_env = env_value(tool);
  if (!from_env.empty()) return from_env;
  const std::string from_config = config_value(tool);
  if (!from_config.empty()) return from_config;
  const std::string bundled = bundled_path(tool);
  if (!bundled.empty()) return bundled;
#ifdef _WIN32
  const std::string from_path = path_lookup(tool);
#else
  const std::string from_path = path_lookup(tool);
#endif
  if (!from_path.empty()) return from_path;
  return {};
}

std::string ToolResolver::resolve(const std::string& tool) const {
  const std::string found = find(tool);
  return found.empty() ? tool : found;
}

std::string ToolResolver::chdman(bool simd) const {
  if (simd && is_x86_64()) {
    const std::string simd_path = find("chdman-simd");
    if (!simd_path.empty()) return simd_path;
  }
  const std::string path = find("chdman");
  return path.empty() ? "chdman" : path;
}

std::string ToolResolver::nintool() const {
  const std::string nintool_path = find("nintool");
  if (!nintool_path.empty()) return nintool_path;
  const std::string nodtool_path = find("nodtool");
  return nodtool_path.empty() ? "nintool" : nodtool_path;
}

std::string ToolResolver::seven_zip() const {
  const std::string override = env("OPENROM_7Z");
  if (!override.empty() && fs::exists(from_utf8(override))) return override;
  for (const char* name : {"7zz", "7z", "7za", "7zr"}) {
    const std::string found = find(name);
    if (!found.empty()) return found;
  }
#ifdef _WIN32
  for (const char* key : {"ProgramFiles", "ProgramFiles(x86)"}) {
    const std::string base = env(key);
    if (base.empty()) continue;
    const fs::path candidate = from_utf8(base) / "7-Zip" / "7z.exe";
    std::error_code ec;
    if (fs::is_regular_file(candidate, ec)) return to_utf8(candidate);
  }
#endif
  return {};
}

bool ToolResolver::simd_available() const {
  return is_x86_64() && !find("chdman-simd").empty();
}

}  // namespace openrom
