#include "catch.hpp"

#include "config.h"
#include "crash_reporting.h"

#include <cstdlib>
#include <fstream>
#include <string>

#include "nlohmann/json.hpp"

namespace {

void set_env(const char* name, const char* value) {
#ifdef _WIN32
  _putenv_s(name, value);
#else
  setenv(name, value, 1);
#endif
}

struct EnvGuard {
  std::string home;
  std::string user;
  EnvGuard() {
    const char* h = std::getenv("HOME");
    const char* u = std::getenv("USER");
    home = h ? h : "";
    user = u ? u : "";
    set_env("HOME", "/home/runneruser");
    set_env("USER", "runneruser");
  }
  ~EnvGuard() {
    set_env("HOME", home.c_str());
    set_env("USER", user.c_str());
  }
};

struct ConfigGuard {
  std::string enabled;
  std::string asked;
  ConfigGuard() {
    const auto config = openrom::load_config();
    enabled = config.at("crash_reporting_enabled");
    asked = config.at("crash_reporting_asked");
  }
  ~ConfigGuard() {
    openrom::set_config_value("crash_reporting_enabled", enabled);
    openrom::set_config_value("crash_reporting_asked", asked);
  }
};

}  // namespace

TEST_CASE("crash reporting is off by default and persists flags") {
  ConfigGuard guard;

  openrom::set_crash_reporting_enabled(false);
  CHECK_FALSE(openrom::crash_reporting_enabled());
  openrom::set_crash_reporting_enabled(true);
  CHECK(openrom::crash_reporting_enabled());
  CHECK(openrom::load_config().at("crash_reporting_enabled") == "true");

  std::ifstream saved_file(openrom::config_file_path());
  REQUIRE(saved_file.good());
  nlohmann::json saved;
  saved_file >> saved;
  CHECK(saved.at("crash_reporting_enabled") == "true");

  openrom::set_crash_reporting_asked(false);
  CHECK_FALSE(openrom::crash_reporting_asked());
  openrom::set_crash_reporting_asked(true);
  CHECK(openrom::crash_reporting_asked());
  CHECK(openrom::load_config().at("crash_reporting_asked") == "true");
}

TEST_CASE("crash reporting never initializes without a DSN") {
  ConfigGuard guard;
  openrom::set_crash_reporting_enabled(true);
  if (!openrom::crash_reporting_configured()) {
    CHECK_FALSE(openrom::init_crash_reporting());
  }
  openrom::shutdown_crash_reporting();
}

TEST_CASE("scrub_crash_event_json removes paths, ROMs, users and arguments") {
  EnvGuard env;
  const std::string event = R"json({
    "event_id": "abc123",
    "release": "5.2.0",
    "platform": "native",
    "user": {"id": "42", "username": "runneruser"},
    "request": {"url": "https://example.test/Game.iso"},
    "breadcrumbs": {"values": [{"message": "C:/Users/runneruser/roms/Game.iso"}]},
    "message": "/home/runneruser/private/notes.txt",
    "extra": {"rom": "D:\\roms\\Chrono Trigger.sfc"},
    "contexts": {
      "os": {"name": "Windows", "version": "10", "username": "runneruser"},
      "runtime": {"name": "native", "version": "5.2.0"},
      "device": {"name": "workstation"}
    },
    "exception": {"values": [{
      "type": "SIGSEGV",
      "value": "failed reading /home/runneruser/roms/Game.iso",
      "stacktrace": {"frames": [{
        "filename": "/home/runneruser/src/main.cpp",
        "abs_path": "/home/runneruser/src/main.cpp",
        "function": "OpenROM::MainWindow::dropEvent",
        "lineno": 42,
        "context_line": "auto rom = open(path);"
      }]}
    }]}
  })json";

  const nlohmann::json scrubbed =
      nlohmann::json::parse(openrom::scrub_crash_event_json(event));

  CHECK_FALSE(scrubbed.contains("user"));
  CHECK_FALSE(scrubbed.contains("request"));
  CHECK_FALSE(scrubbed.contains("breadcrumbs"));
  CHECK_FALSE(scrubbed.contains("extra"));
  CHECK_FALSE(scrubbed.contains("message"));
  CHECK(scrubbed.at("release") ==
        std::string("openrom@") + openrom::read_app_version());
  CHECK(scrubbed.at("contexts").contains("os"));
  CHECK(scrubbed.at("contexts").contains("runtime"));
  CHECK_FALSE(scrubbed.at("contexts").contains("device"));
  CHECK_FALSE(scrubbed.at("contexts").at("os").contains("username"));

  const auto& frame =
      scrubbed.at("exception").at("values").at(0).at("stacktrace").at("frames").at(0);
  CHECK(frame.at("filename") == "main.cpp");
  CHECK_FALSE(frame.contains("abs_path"));
  CHECK_FALSE(frame.contains("context_line"));
  CHECK(frame.at("function") == "OpenROM::MainWindow::dropEvent");

  const std::string dumped = scrubbed.dump();
  CHECK(dumped.find("runneruser") == std::string::npos);
  CHECK(dumped.find("Game.iso") == std::string::npos);
  CHECK(dumped.find("Chrono Trigger") == std::string::npos);
  CHECK(dumped.find("/home/") == std::string::npos);
  CHECK(dumped.find("C:/") == std::string::npos);
  CHECK(dumped.find("[redacted]") != std::string::npos);
}

TEST_CASE("scrub_crash_event_json discards invalid input") {
  CHECK(openrom::scrub_crash_event_json("not json") == "{}");
  CHECK(openrom::scrub_crash_event_json("[]") == "{}");
}
