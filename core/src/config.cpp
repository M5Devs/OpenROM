#include "config.h"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <optional>

#include "common.h"
#include "nlohmann/json.hpp"

#ifdef _WIN32
#  include <windows.h>
#elif defined(__APPLE__)
#  include <mach-o/dyld.h>
#else
#  include <unistd.h>
#endif

namespace openrom {
namespace {

const std::map<std::string, std::string>& default_config() {
  static const std::map<std::string, std::string> values = {
      {"chdman", ""},
      {"chdman-simd", ""},
      {"maxcso", ""},
      {"ecm", ""},
      {"unecm", ""},
      {"nintool", ""},
      {"xdelta3", ""},
      {"simd", "false"},
      {"patch_output_naming", "suffix"},
      {crash_prefs::kCrashReportingEnabled, "false"},
      {crash_prefs::kCrashReportingAsked, "false"}};
  return values;
}

std::optional<std::map<std::string, std::string>>& config_cache() {
  static std::optional<std::map<std::string, std::string>> cache;
  return cache;
}

std::string executable_dir() {
#ifdef _WIN32
  std::wstring buffer(32768, L'\0');
  const DWORD length = GetModuleFileNameW(nullptr, buffer.data(),
                                          static_cast<DWORD>(buffer.size()));
  if (length == 0) return {};
  buffer.resize(length);
  return to_utf8(fs::path(buffer).parent_path());
#elif defined(__APPLE__)
  uint32_t size = 0;
  _NSGetExecutablePath(nullptr, &size);
  std::string buffer(size, '\0');
  if (_NSGetExecutablePath(buffer.data(), &size) != 0) return {};
  buffer.resize(size);
  return to_utf8(fs::weakly_canonical(from_utf8(buffer)).parent_path());
#else
  std::error_code ec;
  const fs::path path = fs::read_symlink("/proc/self/exe", ec);
  if (!ec) return to_utf8(path.parent_path());
  return {};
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
#if defined(_M_ARM64) || defined(__aarch64__) || defined(__arm64__)
  return "arm64";
#else
  return "x86_64";
#endif
}

std::string timestamp_iso() {
  const auto now = std::chrono::system_clock::now();
  const std::time_t time = std::chrono::system_clock::to_time_t(now);
  std::tm tm{};
#ifdef _WIN32
  localtime_s(&tm, &time);
#else
  localtime_r(&time, &tm);
#endif
  char buffer[32]{};
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", &tm);
  return buffer;
}

}  // namespace

const char* kAppName = "OpenROM";

std::string config_directory() {
  fs::path base;
#ifdef _WIN32
  const char* appdata = std::getenv("APPDATA");
  const char* profile = std::getenv("USERPROFILE");
  if (appdata && *appdata) base = from_utf8(appdata);
  else if (profile && *profile) base = from_utf8(profile) / "AppData" / "Roaming";
  else base = fs::current_path();
  base /= kAppName;
#elif defined(__APPLE__)
  const char* home = std::getenv("HOME");
  base = from_utf8(home ? home : "") / "Library" / "Application Support" /
         kAppName;
#else
  const char* xdg = std::getenv("XDG_CONFIG_HOME");
  const char* home = std::getenv("HOME");
  if (xdg && *xdg) base = from_utf8(xdg);
  else base = from_utf8(home ? home : "") / ".config";
  base /= "openrom";
#endif
  std::error_code ec;
  fs::create_directories(base, ec);
  return to_utf8(base);
}

std::string config_file_path() {
  return to_utf8(from_utf8(config_directory()) / "config.json");
}

void ensure_executable_file(const std::string& file_path) {
#ifndef _WIN32
  std::error_code ec;
  if (fs::exists(from_utf8(file_path), ec)) {
    fs::permissions(from_utf8(file_path),
                    fs::perms::owner_exec | fs::perms::group_exec |
                        fs::perms::others_exec,
                    fs::perm_options::add, ec);
  }
#else
  (void)file_path;
#endif
}

std::string default_bundled_path(const std::string& tool) {
  std::error_code ec;
  const fs::path exe_dir = from_utf8(executable_dir());
  fs::path base;
  if (!exe_dir.empty() && fs::is_directory(exe_dir / "assets", ec)) {
    base = exe_dir;
  } else if (fs::is_directory(fs::current_path() / "assets", ec)) {
    base = fs::current_path();
  } else {
    fs::path current = exe_dir;
    for (int i = 0; i < 3 && !current.empty(); ++i) {
      if (fs::is_directory(current / "assets", ec)) {
        base = current;
        break;
      }
      current = current.parent_path();
    }
    if (base.empty()) base = fs::current_path();
  }

  const std::string fname =
      tool + (platform_folder() == "windows" ? ".exe" : "");
  const fs::path bundled = base / "assets" / platform_folder() / arch_folder() /
                           fname;
  if (fs::is_regular_file(bundled, ec)) {
    ensure_executable_file(to_utf8(bundled));
    return to_utf8(bundled);
  }
  const fs::path flat = base / "assets" / platform_folder() / fname;
  if (fs::is_regular_file(flat, ec)) {
    ensure_executable_file(to_utf8(flat));
    return to_utf8(flat);
  }
  ensure_executable_file(fname);
  return fname;
}

std::map<std::string, std::string> load_config() {
  auto& cache = config_cache();
  if (cache) return *cache;
  std::map<std::string, std::string> config = default_config();
  std::ifstream in(from_utf8(config_file_path()), std::ios::binary);
  if (in) {
    try {
      const nlohmann::json json = nlohmann::json::parse(in);
      if (json.is_object()) {
        for (const auto& [key, value] : json.items()) {
          if (value.is_string()) {
            config[key] = value.get<std::string>();
          } else if (value.is_boolean()) {
            config[key] = value.get<bool>() ? "true" : "false";
          } else if (value.is_number()) {
            config[key] = value.dump();
          }
        }
      }
    } catch (...) {
    }
  }
  cache = config;
  return config;
}

bool save_config(const std::map<std::string, std::string>& config) {
  try {
    nlohmann::json json = nlohmann::json::object();
    for (const auto& [key, value] : config) json[key] = value;
    std::ofstream out(from_utf8(config_file_path()),
                      std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out << json.dump(4);
    if (!out) return false;
    config_cache() = config;
    return true;
  } catch (const std::exception& e) {
    std::cerr << "[OpenROM] Warning: Could not save config: " << e.what()
              << "\n";
    return false;
  }
}

bool set_config_value(const std::string& key, const std::string& value) {
  std::map<std::string, std::string> config = load_config();
  config[key] = value;
  return save_config(config);
}

std::string get_tool_path(const std::string& tool) {
  const auto config = load_config();
  const auto it = config.find(tool);
  if (it != config.end() && !it->second.empty() &&
      (fs::exists(from_utf8(it->second)) || from_utf8(it->second).is_absolute())) {
    ensure_executable_file(it->second);
    return it->second;
  }
  return default_bundled_path(tool);
}

std::string patch_output_naming() {
  const auto config = load_config();
  const auto it = config.find(patch_prefs::kOutputNaming);
  if (it != config.end() && !it->second.empty()) return it->second;
  return "suffix";
}

std::string read_app_version() {
#ifdef APP_VERSION
  if (std::string(APP_VERSION).size() > 0) return APP_VERSION;
#endif
  std::error_code ec;
  const fs::path exe_version = from_utf8(executable_dir()) / "VERSION";
  if (fs::exists(exe_version, ec)) {
    std::ifstream in(exe_version);
    std::string value;
    if (std::getline(in, value)) return trim(value);
  }
  if (fs::exists("VERSION", ec)) {
    std::ifstream in("VERSION");
    std::string value;
    if (std::getline(in, value)) return trim(value);
  }
  return "unknown";
}

void log_message(const std::string& message) {
  const std::string timestamp = timestamp_iso();
  const std::string formatted = "[" + timestamp + "] " + message;
  std::cout << formatted << "\n";
  try {
    const fs::path log_dir = from_utf8(config_directory()) / "logs";
    std::error_code ec;
    fs::create_directories(log_dir, ec);
    const std::string date = timestamp.substr(0, 10);
    std::ofstream out(log_dir / ("openrom_" + date + ".log"),
                      std::ios::binary | std::ios::app);
    if (out) out << formatted << "\n";
  } catch (...) {
  }
}

}  // namespace openrom
