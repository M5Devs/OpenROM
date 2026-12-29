#include "crash_reporting.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <regex>
#include <string>

#include "common.h"
#include "config.h"
#include "nlohmann/json.hpp"

#ifdef OPENROM_WITH_SENTRY
#include <sentry.h>
#endif

// Set by CMake. An empty DSN is the default, so local builds never call into
// the network and can run complete crash-reporting unit tests.
#ifndef OPENROM_SENTRY_DSN
#define OPENROM_SENTRY_DSN ""
#endif

namespace openrom {
namespace {

constexpr const char* kRedacted = "[redacted]";

std::string env_value(const char* name) {
  const char* value = std::getenv(name);
  return value ? std::string(value) : std::string();
}

void replace_all(std::string& text, const std::string& from,
                 const std::string& to) {
  if (from.empty()) return;
  size_t position = 0;
  while ((position = text.find(from, position)) != std::string::npos) {
    text.replace(position, from.size(), to);
    position += to.size();
  }
}

std::string scrub_text(const std::string& input) {
  std::string text = input;
  // Remove the home directory and the account name before the generic path
  // rules so a bare username in a message is redacted too.
  for (const char* variable : {"HOME", "USERPROFILE"}) {
    const std::string home = env_value(variable);
    if (!home.empty()) replace_all(text, home, kRedacted);
  }
  for (const char* variable : {"USER", "USERNAME", "LOGNAME"}) {
    const std::string user = env_value(variable);
    if (user.size() >= 2) replace_all(text, user, kRedacted);
  }

  static const std::regex win_path(R"([A-Za-z]:[\\/][^ \t\r\n"']*)");
  static const std::regex unc_path(R"(\\\\[^ \t\r\n"']+)");
  static const std::regex unix_path(R"((^|[\s"'(=:])/[^ \t\r\n"')]+)");
  static const std::regex relative_path(
      R"([A-Za-z0-9_.-]+(?:/[A-Za-z0-9_.-]+)+)");
  static const std::regex rom_file(
      R"([A-Za-z0-9_.\- ]+\.(?:iso|bin|cue|chd|gba|gbc|gb|nds|n64|z64|v64|)"
      R"(sfc|smc|nes|fds|pce|md|gen|32x|sms|gg|cdi|gdi|rvz|wbfs|wad|zip|7z|)"
      R"(rar|bps|ups|ips|xdelta))",
      std::regex::icase);

  text = std::regex_replace(text, win_path, kRedacted);
  text = std::regex_replace(text, unc_path, kRedacted);
  text = std::regex_replace(text, unix_path, std::string("$1") + kRedacted);
  text = std::regex_replace(text, relative_path, kRedacted);
  text = std::regex_replace(text, rom_file, kRedacted);
  return text;
}

void scrub_all_strings(nlohmann::json& value) {
  if (value.is_string()) {
    value = scrub_text(value.get<std::string>());
    return;
  }
  if (value.is_array()) {
    for (auto& element : value) scrub_all_strings(element);
    return;
  }
  if (value.is_object()) {
    for (auto& [key, element] : value.items()) {
      (void)key;
      scrub_all_strings(element);
    }
  }
}

void scrub_stacktrace(nlohmann::json& stacktrace) {
  if (!stacktrace.is_object()) return;
  auto frames = stacktrace.find("frames");
  if (frames == stacktrace.end() || !frames->is_array()) return;
  for (auto& frame : *frames) {
    if (!frame.is_object()) continue;
    for (const char* key : {"abs_path", "package", "symbol_addr",
                            "context_line", "source_link", "pre_context",
                            "post_context", "vars"}) {
      frame.erase(key);
    }
    auto filename = frame.find("filename");
    if (filename != frame.end()) {
      if (filename->is_string()) {
        std::string name = filename->get<std::string>();
        const size_t slash = name.find_last_of("/\\");
        if (slash != std::string::npos) name = name.substr(slash + 1);
        *filename = name.empty() ? std::string(kRedacted) : name;
      } else {
        frame.erase(filename);
      }
    }
    scrub_all_strings(frame);
  }
}

void scrub_exception(nlohmann::json& exception) {
  if (!exception.is_object()) return;
  auto values = exception.find("values");
  if (values == exception.end() || !values->is_array()) return;
  for (auto& entry : *values) {
    if (!entry.is_object()) continue;
    auto stacktrace = entry.find("stacktrace");
    if (stacktrace != entry.end()) scrub_stacktrace(*stacktrace);
    scrub_all_strings(entry);
  }
}

void scrub_threads(nlohmann::json& threads) {
  if (!threads.is_object()) return;
  auto values = threads.find("values");
  if (values == threads.end() || !values->is_array()) return;
  for (auto& entry : *values) {
    if (!entry.is_object()) continue;
    entry.erase("name");
    auto stacktrace = entry.find("stacktrace");
    if (stacktrace != entry.end()) scrub_stacktrace(*stacktrace);
    scrub_all_strings(entry);
  }
}

nlohmann::json scrub_contexts(const nlohmann::json& contexts) {
  nlohmann::json clean = nlohmann::json::object();
  if (!contexts.is_object()) return clean;
  const auto os = contexts.find("os");
  if (os != contexts.end() && os->is_object()) {
    nlohmann::json sanitized = nlohmann::json::object();
    for (const char* key : {"name", "version", "build", "kernel_version",
                            "machine"}) {
      const auto value = os->find(key);
      if (value != os->end()) sanitized[key] = *value;
    }
    clean["os"] = sanitized;
  }
  const auto runtime = contexts.find("runtime");
  if (runtime != contexts.end() && runtime->is_object()) {
    nlohmann::json sanitized = nlohmann::json::object();
    for (const char* key : {"name", "version", "build"}) {
      const auto value = runtime->find(key);
      if (value != runtime->end()) sanitized[key] = *value;
    }
    clean["runtime"] = sanitized;
  }
  return clean;
}

#ifdef OPENROM_WITH_SENTRY
sentry_value_t before_send(sentry_value_t event, sentry_hint_t* /*hint*/,
                           void* /*user_data*/) {
  // Never forward an event we could not scrub: dropping it is safer than
  // leaking a path or ROM name.
  char* raw = sentry_value_to_json(event);
  if (!raw) {
    sentry_value_decref(event);
    return sentry_value_new_null();
  }
  std::string scrubbed = scrub_crash_event_json(raw);
  sentry_free(raw);
  sentry_value_t clean =
      sentry_value_from_json(scrubbed.c_str(), scrubbed.size());
  if (sentry_value_is_null(clean)) {
    sentry_value_decref(event);
    return sentry_value_new_null();
  }
  sentry_value_decref(event);
  return clean;
}

bool g_initialized = false;
std::string g_release;
#endif

}  // namespace

bool crash_reporting_configured() {
#ifdef OPENROM_WITH_SENTRY
  return !crash_reporting_dsn().empty();
#else
  return false;
#endif
}

std::string crash_reporting_dsn() { return OPENROM_SENTRY_DSN; }

bool crash_reporting_enabled() {
  const auto config = load_config();
  const auto it = config.find(crash_prefs::kCrashReportingEnabled);
  return it != config.end() && it->second == "true";
}

void set_crash_reporting_enabled(bool enabled) {
  set_config_value(crash_prefs::kCrashReportingEnabled,
                   enabled ? "true" : "false");
}

bool crash_reporting_asked() {
  const auto config = load_config();
  const auto it = config.find(crash_prefs::kCrashReportingAsked);
  return it != config.end() && it->second == "true";
}

void set_crash_reporting_asked(bool asked) {
  set_config_value(crash_prefs::kCrashReportingAsked, asked ? "true" : "false");
}

bool init_crash_reporting() {
#ifdef OPENROM_WITH_SENTRY
  if (!crash_reporting_enabled()) return false;
  const std::string dsn = crash_reporting_dsn();
  if (dsn.empty()) return false;
  if (g_initialized) return true;

  sentry_options_t* options = sentry_options_new();
  if (!options) return false;
  sentry_options_set_dsn(options, dsn.c_str());
  g_release = std::string("openrom@") + read_app_version();
  sentry_options_set_release(options, g_release.c_str());
  sentry_options_set_environment(options, "production");
  sentry_options_set_sample_rate(options, 1.0);
  sentry_options_set_traces_sample_rate(options, 0.0);
  sentry_options_set_auto_session_tracking(options, 0);
  sentry_options_set_before_send(options, before_send, nullptr);

  const std::string database =
      to_utf8(from_utf8(config_directory()) / "sentry-native");
  sentry_options_set_database_path(options, database.c_str());

  if (sentry_init(options) != 0) {
    sentry_options_free(options);
    return false;
  }
  g_initialized = true;
  return true;
#else
  return false;
#endif
}

void shutdown_crash_reporting() {
#ifdef OPENROM_WITH_SENTRY
  if (!g_initialized) return;
  sentry_close();
  g_initialized = false;
#endif
}

std::string scrub_crash_event_json(const std::string& event_json) {
  nlohmann::json event = nlohmann::json::parse(event_json, nullptr, false);
  if (event.is_discarded() || !event.is_object()) return "{}";

  // Anonymize stack traces before the generic pass so the basename survives.
  auto exception = event.find("exception");
  if (exception != event.end()) scrub_exception(*exception);
  auto threads = event.find("threads");
  if (threads != event.end()) scrub_threads(*threads);

  nlohmann::json clean = nlohmann::json::object();
  for (const char* key : {"event_id", "timestamp", "level", "platform", "sdk",
                          "exception", "threads"}) {
    const auto value = event.find(key);
    if (value != event.end()) clean[key] = *value;
  }
  if (event.contains("contexts")) {
    clean["contexts"] = scrub_contexts(event["contexts"]);
  }
  clean["release"] = std::string("openrom@") + read_app_version();
  clean["environment"] = "production";
  clean["platform"] = "native";

  scrub_all_strings(clean);
  return clean.dump();
}

}  // namespace openrom
