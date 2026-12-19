#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace openrom {

namespace fs = std::filesystem;

inline thread_local std::string g_last_error;

inline void set_error(const std::string& message) { g_last_error = message; }
inline std::string last_error() { return g_last_error; }
inline void clear_error() { g_last_error.clear(); }

inline fs::path from_utf8(const std::string& value) {
#ifdef _WIN32
  return fs::u8path(value);
#else
  return fs::path(value);
#endif
}

inline std::string to_utf8(const fs::path& path) {
#ifdef _WIN32
  return path.u8string();
#else
  return path.string();
#endif
}

inline std::string lower_ascii(std::string value) {
  std::transform(value.begin(), value.end(), value.begin(),
                 [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  return value;
}

inline std::string upper_ascii(std::string value) {
  std::transform(value.begin(), value.end(), value.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  return value;
}

inline std::string trim(const std::string& value) {
  const auto begin = value.find_first_not_of(" \t\r\n");
  if (begin == std::string::npos) return {};
  const auto end = value.find_last_not_of(" \t\r\n");
  return value.substr(begin, end - begin + 1);
}

inline std::string trim_right(const std::string& value) {
  const auto end = value.find_last_not_of(std::string(" \0\t\r\n", 5));
  if (end == std::string::npos) return {};
  return value.substr(0, end + 1);
}

inline bool ends_with_icase(const std::string& value, const std::string& suffix) {
  if (suffix.size() > value.size()) return false;
  const auto offset = value.size() - suffix.size();
  for (size_t i = 0; i < suffix.size(); ++i) {
    const auto a = static_cast<unsigned char>(value[offset + i]);
    const auto b = static_cast<unsigned char>(suffix[i]);
    if (std::tolower(a) != std::tolower(b)) return false;
  }
  return true;
}

inline bool path_exists(const fs::path& path) {
  std::error_code ec;
  return fs::is_regular_file(path, ec);
}

inline uint64_t path_size(const fs::path& path) {
  std::error_code ec;
  const auto size = fs::file_size(path, ec);
  return ec ? 0 : static_cast<uint64_t>(size);
}

inline std::vector<uint8_t> read_prefix(const fs::path& path, size_t max_bytes) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return {};
  in.seekg(0, std::ios::end);
  const auto total = in.tellg();
  if (total < 0) return {};
  const auto wanted = std::min<uint64_t>(static_cast<uint64_t>(total), max_bytes);
  in.seekg(0, std::ios::beg);
  std::vector<uint8_t> data(static_cast<size_t>(wanted));
  if (wanted > 0) {
    in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(wanted));
    data.resize(static_cast<size_t>(in.gcount()));
  }
  return data;
}

inline std::vector<uint8_t> read_file(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return {};
  in.seekg(0, std::ios::end);
  const auto total = in.tellg();
  if (total < 0) return {};
  in.seekg(0, std::ios::beg);
  std::vector<uint8_t> data(static_cast<size_t>(total));
  if (!data.empty()) {
    in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
    data.resize(static_cast<size_t>(in.gcount()));
  }
  return data;
}

inline bool write_file(const fs::path& path, const std::vector<uint8_t>& data) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  if (!data.empty()) {
    out.write(reinterpret_cast<const char*>(data.data()),
              static_cast<std::streamsize>(data.size()));
  }
  return static_cast<bool>(out);
}

inline uint64_t free_space_bytes(const fs::path& path) {
  std::error_code ec;
  fs::path probe = path;
  while (!probe.empty() && !fs::exists(probe, ec)) {
    probe = probe.parent_path();
  }
  if (probe.empty()) probe = fs::current_path(ec);
  const auto info = fs::space(probe, ec);
  return ec ? 0 : static_cast<uint64_t>(info.available);
}

inline uint64_t total_space_bytes(const fs::path& path) {
  std::error_code ec;
  fs::path probe = path;
  while (!probe.empty() && !fs::exists(probe, ec)) {
    probe = probe.parent_path();
  }
  if (probe.empty()) probe = fs::current_path(ec);
  const auto info = fs::space(probe, ec);
  return ec ? 0 : static_cast<uint64_t>(info.capacity);
}

inline std::string basename(const fs::path& path) { return to_utf8(path.filename()); }
inline std::string dirname(const fs::path& path) { return to_utf8(path.parent_path()); }

inline std::string human_bytes(int64_t size) {
  const char* units[] = {"B", "KB", "MB", "GB", "TB"};
  double value = static_cast<double>(size < 0 ? -size : size);
  int unit = 0;
  while (value >= 1024.0 && unit < 4) {
    value /= 1024.0;
    ++unit;
  }
  char buffer[64];
  std::snprintf(buffer, sizeof(buffer), "%.1f %s", value, units[unit]);
  std::string text(buffer);
  return size < 0 ? "-" + text : text;
}

inline std::string format_bytes(int64_t size) {
  const char* units[] = {"B", "KB", "MB", "GB"};
  double value = static_cast<double>(size);
  for (const char* unit : units) {
    if (value < 1024.0) {
      char buffer[64];
      std::snprintf(buffer, sizeof(buffer), "%.1f %s", value, unit);
      return buffer;
    }
    value /= 1024.0;
  }
  char buffer[64];
  std::snprintf(buffer, sizeof(buffer), "%.1f TB", value);
  return buffer;
}

inline std::string json_escape(const std::string& value) {
  std::string out;
  out.reserve(value.size() + 8);
  for (unsigned char c : value) {
    switch (c) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (c < 0x20) {
          char buffer[8];
          std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
          out += buffer;
        } else {
          out.push_back(static_cast<char>(c));
        }
    }
  }
  return out;
}

inline std::string json_string(const std::string& value) {
  return "\"" + json_escape(value) + "\"";
}

inline std::string json_optional_string(const std::optional<std::string>& value) {
  return value ? json_string(*value) : "null";
}

inline std::string json_bool(bool value) { return value ? "true" : "false"; }

}  // namespace openrom
