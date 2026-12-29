#pragma once

#include <string>

namespace openrom {

// Strict opt-in crash reporting. Both flags live in config.json.
bool crash_reporting_enabled();
void set_crash_reporting_enabled(bool enabled);
bool crash_reporting_asked();
void set_crash_reporting_asked(bool asked);

// True when this build carries a non-empty compile-time DSN.
bool crash_reporting_configured();
std::string crash_reporting_dsn();

// Start Sentry only when reporting is enabled and a DSN is configured.
// Returns true when the SDK is active. Safe to call repeatedly.
bool init_crash_reporting();
void shutdown_crash_reporting();

// The privacy scrubbing used by the Sentry `before_send` hook. It keeps only
// the OpenROM release, OS/architecture and anonymized stack traces, and removes
// paths, ROM filenames, usernames and command-line arguments. Exposed so the
// scrubbing can be unit tested without a live Sentry client.
std::string scrub_crash_event_json(const std::string& event_json);

}  // namespace openrom
