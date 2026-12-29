#pragma once

#include <map>
#include <string>

namespace openrom {

extern const char* kAppName;

std::string config_directory();
std::string config_file_path();
void ensure_executable_file(const std::string& file_path);
std::string default_bundled_path(const std::string& tool);
std::map<std::string, std::string> load_config();
bool save_config(const std::map<std::string, std::string>& config);
bool set_config_value(const std::string& key, const std::string& value);
std::string get_tool_path(const std::string& tool);
std::string read_app_version();
void log_message(const std::string& message);

namespace patch_prefs {
inline constexpr const char* kOutputNaming = "patch_output_naming";
}

namespace crash_prefs {
inline constexpr const char* kCrashReportingEnabled =
    "crash_reporting_enabled";
inline constexpr const char* kCrashReportingAsked = "crash_reporting_asked";
}  // namespace crash_prefs

// Returns the configured patched-output naming mode ("suffix", "patched" or
// "patch"). Defaults to "suffix".
std::string patch_output_naming();

namespace online_prefs {
inline constexpr const char* kAutoUpdateEnabled = "online_auto_update_enabled";
inline constexpr const char* kRaEnabled = "online_ra_enabled";
inline constexpr const char* kRaApiKey = "online_ra_api_key";
inline constexpr const char* kRaUsername = "online_ra_username";
inline constexpr const char* kHasheousEnabled = "online_hasheous_enabled";
}  // namespace online_prefs

}  // namespace openrom
