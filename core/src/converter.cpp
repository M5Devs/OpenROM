#include "converter.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <optional>
#include <regex>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#include <process.h>
#endif
#include <thread>

#include "common.h"
#include "detector.h"
#include "modules.h"
#include "hash.h"
#include "process.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

const std::vector<std::string> kCdPlatforms = {
    "PS1",       "Dreamcast", "Saturn", "Sega CD", "PC-Engine CD",
    "Neo Geo CD", "CD",       "3DO",    "CD-i"};

const std::vector<std::string> kDvdPlatforms = {
    "PS2", "Xbox", "Xbox 360", "PSP", "GameCube", "Wii", "Wii U", "DVD"};

const std::map<std::string, std::string> kChdCdCompression = {
    {"Normal", "cdlz"}, {"High", "cdzs,cdlz"}, {"Max", "cdlz,cdzs,flac"}};

const std::map<std::string, std::string> kChdDvdCompression = {
    {"Normal", "zlib"}, {"High", "zstd,zlib,huff"}, {"Max", "zstd,zlib,huff,flac"}};

std::string strip_quotes(std::string value) {
  value = trim(value);
  if (value.size() >= 2) {
    const char first = value.front();
    const char last = value.back();
    if ((first == '"' && last == '"') || (first == '\'' && last == '\'')) {
      return value.substr(1, value.size() - 2);
    }
  }
  return value;
}

std::string stem_of(const std::string& path) {
  const std::string name = basename(from_utf8(path));
  const auto dot = name.find_last_of('.');
  return dot == std::string::npos ? name : name.substr(0, dot);
}

std::string extension_of(const std::string& path) {
  const std::string name = basename(from_utf8(path));
  const auto dot = name.find_last_of('.');
  return dot == std::string::npos ? std::string() : name.substr(dot + 1);
}

bool is_nintendo_disc_platform(const std::string& platform) {
  const std::string lower = lower_ascii(platform);
  return (lower.find("gamecube") != std::string::npos ||
          lower.find("wii") != std::string::npos) &&
         lower.find("wii u") == std::string::npos;
}

bool platform_matches(const std::string& platform,
                      const std::vector<std::string>& keywords) {
  const std::string lower_platform = lower_ascii(platform);
  for (const auto& keyword : keywords) {
    const std::string lower_keyword = lower_ascii(keyword);
    if (lower_platform == lower_keyword ||
        lower_platform.find(lower_keyword) != std::string::npos) {
      return true;
    }
  }
  return false;
}

bool contains(const std::vector<std::string>& values, const std::string& value) {
  return std::find(values.begin(), values.end(), value) != values.end();
}

std::optional<double> parse_progress_line(const std::string& raw_line) {
  const std::string line = lower_ascii(raw_line);
  for (const char* skip : {"cpu", "memory", "ram", "disk", "swap", "usage", "load"}) {
    if (line.find(skip) != std::string::npos) return std::nullopt;
  }

  static const std::regex percent(R"((\d+(?:\.\d+)?)\s*%)");
  std::smatch match;
  if (std::regex_search(raw_line, match, percent)) {
    try {
      return std::stod(match[1].str());
    } catch (...) {
      return std::nullopt;
    }
  }

  static const std::regex wrote(
      R"(Wrote\s+(\d+)\s+of\s+(\d+)\s+bytes)", std::regex::icase);
  if (std::regex_search(raw_line, match, wrote)) {
    const double written = std::stod(match[1].str());
    const double total = std::stod(match[2].str());
    if (total > 0) return written / total * 100.0;
  }

  static const std::regex mib(
      R"((\d+(?:\.\d+)?)\s*(?:MiB|MB)\s*/\s*(\d+(?:\.\d+)?)\s*(?:MiB|MB))",
      std::regex::icase);
  if (std::regex_search(raw_line, match, mib)) {
    const double written = std::stod(match[1].str());
    const double total = std::stod(match[2].str());
    if (total > 0) return written / total * 100.0;
  }
  return std::nullopt;
}

}  // namespace

std::vector<std::string> clean_command_args(
    const std::vector<std::string>& args) {
  std::vector<std::string> cleaned;
  cleaned.reserve(args.size());
  for (const auto& arg : args) cleaned.push_back(strip_quotes(arg));
  return cleaned;
}

std::vector<std::string> split_command_args(const std::string& command_line) {
  std::vector<std::string> result;
  std::string current;
  bool in_double_quotes = false;
  bool in_single_quotes = false;
  for (char c : command_line) {
    if (c == '"' && !in_single_quotes) {
      in_double_quotes = !in_double_quotes;
    } else if (c == '\'' && !in_double_quotes) {
      in_single_quotes = !in_single_quotes;
    } else if (c == ' ' && !in_double_quotes && !in_single_quotes) {
      if (!current.empty()) {
        result.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(c);
    }
  }
  if (!current.empty()) result.push_back(current);
  return clean_command_args(result);
}

Converter::Converter(ToolResolver* resolver, LogCallback log,
                     ProgressCallback progress)
    : resolver_(resolver), log_callback_(std::move(log)),
      progress_callback_(std::move(progress)) {
  if (!resolver_) {
    owned_resolver_ = std::make_unique<ToolResolver>();
    resolver_ = owned_resolver_.get();
  }
}

void Converter::stop() { stopped_ = true; }

void Converter::log(ConversionJob& job, const std::string& message) {
  job.log_lines.push_back(message);
  if (log_callback_) log_callback_(message);
}

bool Converter::convert(ConversionJob& job) {
  stopped_ = false;
  job.status = "Converting";
  job.error.clear();
  job.log_lines.clear();
  job.output_paths.clear();
  job.temp_files.clear();
  job.progress = 0.0;
  job.original_size = static_cast<int64_t>(path_size(from_utf8(job.filepath)));
  {
    std::error_code ec;
    fs::create_directories(from_utf8(job.output_dir), ec);
  }

  bool ok = false;
  try {
    ok = dispatch(job);
  } catch (const std::exception& error) {
    job.error = error.what();
    log(job, std::string("[ERROR] ") + error.what());
    ok = false;
  }

  // --verify / --verify-after / --delete-source all require a successful
  // integrity check. --delete-source implies verification so a source is
  // never removed just because the encoder exited 0.
  const bool verification_requested =
      job.verify || job.verify_after || job.delete_source;
  if (verification_requested) {
    if (!ok) {
      log(job, "[VERIFY] Verify failed: conversion did not complete");
    } else {
      ok = verify_output(job);
      log(job, ok ? "[VERIFY] Verify passed" : "[VERIFY] Verify failed");
      if (!ok && job.error.empty()) {
        job.error = "Integrity verification failed; source files preserved.";
        log(job, "[ERROR] " + job.error);
      }
    }
  }

  // Source files are the input plus its common companions (.cue for .bin
  // inputs, and the .bin/.cue/.gdi set for CD images).
  if (ok && job.delete_source) {
    ok = delete_source_files(job);
    if (ok) log(job, "[DELETE] Source files removed after successful conversion");
    else log(job, "[WARN] Could not remove all source files: " + job.error);
  }

  const int64_t measured_output = measure_outputs(job);
  if (!job.output_paths.empty()) {
    for (const auto& output : job.output_paths) {
      const int64_t output_bytes =
          static_cast<int64_t>(path_size(from_utf8(output)));
      log(job, "[OUTPUT] " + output + " (" + human_bytes(output_bytes) + ")");
    }
    const int64_t saved_bytes = job.original_size - measured_output;
    const double saved_percent =
        job.original_size > 0
            ? static_cast<double>(saved_bytes) /
                  static_cast<double>(job.original_size) * 100.0
            : 0.0;
    std::ostringstream size_line;
    size_line << "[SIZE] Input " << human_bytes(job.original_size)
              << " -> Output " << human_bytes(measured_output) << " | saved "
              << human_bytes(saved_bytes) << " (" << std::fixed
              << std::setprecision(1) << saved_percent << "%)";
    log(job, size_line.str());
  }
  if (ok) job.output_size = measured_output;
  job.status = ok ? "Done" : "Failed";
  cleanup(job);
  return ok;
}

bool Converter::verify_output(ConversionJob& job) {
  if (job.output_paths.empty()) {
    job.error = "No output file was produced; cannot verify.";
    log(job, "[VERIFY] " + job.error);
    return false;
  }
  const std::string output = job.output_paths.back();
  if (!path_exists(from_utf8(output))) {
    job.error = "Output file missing; cannot verify: " + output;
    log(job, "[VERIFY] " + job.error);
    return false;
  }

  const std::string ext = lower_ascii(extension_of(output));
  const std::string target = upper_ascii(job.target_format);
  log(job, "[VERIFY] Checking " + basename(from_utf8(output)) + " ...");

  if (ext == "chd") {
    const bool ok = run_command(
        job, {resolver_->chdman(job.simd), "verify", "-i", output});
    if (ok) log(job, "[VERIFY] CHD integrity OK");
    return ok;
  }
  if (ext == "rvz" || ext == "wia" || ext == "gcz" || ext == "wbfs") {
    const bool ok =
        run_command(job, {resolver_->nintool(), "verify", "-i", output});
    if (ok) log(job, "[VERIFY] " + upper_ascii(ext) + " integrity OK");
    return ok;
  }
  if (ext == "cso" || ext == "zso" || ext == "ciso") {
    return verify_cso(job, output);
  }

  // Extracting a CHD can still be verified against the source CHD. Any other
  // route has no trustworthy verifier, so preserve the source.
  if (upper_ascii(extension_of(job.filepath)) == "CHD" &&
      (target == "ISO" || target == "BIN" || target == "BIN/CUE")) {
    const bool ok = run_command(
        job, {resolver_->chdman(job.simd), "verify", "-i", job.filepath});
    if (ok) log(job, "[VERIFY] Source CHD integrity OK");
    return ok;
  }

  job.error = "No integrity verifier available for " + target +
              "; source files preserved.";
  log(job, "[VERIFY] " + job.error);
  return false;
}

bool Converter::verify_cso(ConversionJob& job, const std::string& output) {
  // Nintendo CISO images are written by nintool and verified by nintool.
  FileInfo info;
  std::string detect_error;
  if (detect_file(output, info, detect_error) &&
      is_nintendo_disc_platform(info.platform)) {
    const bool ok =
        run_command(job, {resolver_->nintool(), "verify", "-i", output});
    if (ok) log(job, "[VERIFY] CISO integrity OK");
    return ok;
  }

  if (upper_ascii(extension_of(job.filepath)) != "ISO") {
    job.error = "CSO verification needs an ISO source to compare against.";
    log(job, "[VERIFY] " + job.error);
    return false;
  }

  const std::string temp = output + ".verify.iso";
  std::error_code ec;
  fs::remove(from_utf8(temp), ec);
  const bool decompressed =
      run_command(job, {resolver_->resolve("maxcso"), "--decompress", output,
                        "-o", temp});
  if (!decompressed) {
    fs::remove(from_utf8(temp), ec);
    return false;
  }

  std::string source_hash;
  std::string output_hash;
  std::string hash_error;
  const bool source_ok =
      sha256_file(job.filepath, source_hash, hash_error);
  const bool output_ok = sha256_file(temp, output_hash, hash_error);
  fs::remove(from_utf8(temp), ec);
  if (!source_ok || !output_ok) {
    job.error = "CSO verification failed: " + hash_error;
    log(job, "[VERIFY] " + job.error);
    return false;
  }
  if (source_hash != output_hash) {
    job.error = "CSO verification failed: decompressed data differs from source.";
    log(job, "[VERIFY] " + job.error);
    return false;
  }
  log(job, "[VERIFY] CSO decompressed data matches source SHA-256");
  return true;
}

bool Converter::delete_source_files(ConversionJob& job) {
  const fs::path src = from_utf8(job.filepath);
  const std::string base = stem_of(job.filepath);
  const fs::path dir = src.parent_path();
  std::vector<fs::path> companions;
  companions.push_back(src);
  // Common source companions to remove together with the input.
  const std::vector<std::string> exts = {".cue", ".bin", ".gdi", ".ccd", ".sub", ".img"};
  for (const auto& ext : exts) {
    fs::path cand = dir / (base + ext);
    if (cand != src && path_exists(cand)) companions.push_back(cand);
  }
  bool all_ok = true;
  for (const auto& p : companions) {
    std::error_code ec;
    if (fs::exists(p, ec) && !fs::remove(p, ec)) {
      all_ok = false;
      if (job.error.empty()) job.error = "Failed to remove: " + p.string();
      log(job, "[DELETE] Failed to remove: " + p.string());
    } else {
      log(job, "[DELETE] Removed: " + basename(p));
    }
  }
  return all_ok;
}

bool Converter::dispatch(ConversionJob& job) {
  FileInfo info;
  std::string error;
  if (!detect_file(job.filepath, info, error)) {
    job.error = error;
    log(job, "[ERROR] " + error);
    return false;
  }
  if (!trim(job.force_platform).empty()) {
    log(job, "[INFO] Platform override: using '" + job.force_platform +
                 "' (auto-detected: " + info.platform + ")");
    info.platform = trim(job.force_platform);
  }

  const std::string fmt = info.format;
  const std::string tgt = upper_ascii(job.target_format);

  // CUE files are only a few hundred bytes; include the paired BIN so the
  // input size in the final summary reflects the disc image, not the cue sheet.
  job.original_size = info.size_bytes;
  if (fmt == "CUE" && info.paired_bin) {
    job.original_size +=
        static_cast<int64_t>(path_size(from_utf8(*info.paired_bin)));
  }
  log(job, "[ROUTE] " + fmt + " -> " + tgt + " (platform: " +
               (info.platform.empty() ? "unknown" : info.platform) + ")");

  if (fmt == "ECM") return from_ecm(job, job.filepath, tgt);

  const std::vector<std::string> valid = get_valid_targets(fmt);
  const bool special = tgt == "BIN/CUE" || tgt == "FILES" || tgt == "WIA" ||
                       tgt == "WBFS" || tgt == "GCZ";
  if (!contains(valid, tgt) && !special) {
    std::ostringstream supported;
    for (size_t i = 0; i < valid.size(); ++i) {
      if (i) supported << ", ";
      supported << valid[i];
    }
    job.error = "Cannot convert " + fmt + " → " + tgt +
                ". Supported targets for " + fmt + ": " +
                (valid.empty() ? "none" : supported.str());
    log(job, "[ERROR] " + job.error);
    return false;
  }

  if (tgt == "CISO" && fmt == "ISO") {
    return is_nintendo_disc_platform(info.platform)
               ? to_nintool(job, job.filepath, "CISO")
               : to_cso(job, job.filepath);
  }
  if (fmt == "CISO" && tgt == "ISO") {
    return is_nintendo_disc_platform(info.platform)
               ? from_nintool(job, job.filepath)
               : cso_to_iso(job, job.filepath);
  }
  if (tgt == "CHD") return to_chd(job, job.filepath, info);
  if (fmt == "CHD" && (tgt == "ISO" || tgt == "BIN" || tgt == "BIN/CUE")) {
    return from_chd(job, job.filepath, info);
  }
  if (tgt == "CSO" || tgt == "ZSO") return to_cso(job, job.filepath);
  if (tgt == "RVZ" || tgt == "WIA" || tgt == "WBFS" || tgt == "GCZ") {
    return to_nintool(job, job.filepath, tgt);
  }
  if ((fmt == "RVZ" || fmt == "WIA" || fmt == "WBFS" || fmt == "GCZ") &&
      tgt == "ISO") {
    return from_nintool(job, job.filepath);
  }
  if ((fmt == "CSO" || fmt == "ZSO") && tgt == "ISO") {
    return cso_to_iso(job, job.filepath);
  }
  if (tgt == "ECM") return to_ecm(job, job.filepath);

  job.error = "Unhandled conversion route: " + fmt + " → " + tgt;
  log(job, "[ERROR] " + job.error);
  return false;
}

bool Converter::to_chd(ConversionJob& job, const std::string& src,
                       const FileInfo& info) {
  const std::string tool = resolver_->chdman(job.simd);
  const std::string out = out_path(job, src, ".chd");
  const std::string media = lower_ascii(trim(job.media));
  const std::string platform = info.platform;

  std::string sub_cmd;
  if (media == "dvd") {
    sub_cmd = "createdvd";
  } else if (media == "cd") {
    sub_cmd = "createcd";
  } else if (info.format == "GDI" || info.format == "CUE" ||
             info.format == "BIN" || info.format == "CDI") {
    sub_cmd = "createcd";
  } else if (info.format == "ISO" || info.format == "IMG") {
    if (platform_matches(platform, kCdPlatforms)) {
      sub_cmd = "createcd";
    } else if (platform_matches(platform, kDvdPlatforms)) {
      sub_cmd = "createdvd";
    } else {
      job.error = "Unsupported or ambiguous media type for platform '" +
                  platform + "'. Please specify --media cd or --media dvd.";
      log(job, "[ERROR] " + job.error);
      return false;
    }
  } else {
    sub_cmd = "createcd";
  }

  const auto& compression_map =
      sub_cmd == "createcd" ? kChdCdCompression : kChdDvdCompression;
  const std::string default_codec = sub_cmd == "createcd" ? "cdlz" : "zlib";
  std::string codec = compression_map.count(job.compression)
                          ? compression_map.at(job.compression)
                          : default_codec;
  if (sub_cmd == "createcd") {
    const std::string audio = lower_ascii(trim(job.audio_codec));
    if (audio == "vorbis") codec = "cdlz,cdav";
    if (audio == "flac") codec = "cdlz,cdfl";
  }

  std::vector<std::string> args = {tool, sub_cmd, "-i", src, "-o", out,
                                   "--compression", codec};
  if (info.format == "BIN") {
    std::string cue = info.paired_cue.value_or("");
    if (cue.empty()) cue = auto_cue(job, src);
    if (!cue.empty()) {
      auto it = std::find(args.begin(), args.end(), src);
      if (it != args.end()) *it = cue;
    }
  }

  log(job, "[CHD] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(out)));
  return run_command(job, args);
}

bool Converter::from_chd(ConversionJob& job, const std::string& src,
                         const FileInfo& info) {
  const std::string tool = resolver_->chdman(job.simd);
  const std::string chd_type = info.chd_type.value_or("cd");
  const std::string tgt = upper_ascii(job.target_format);
  std::vector<std::string> args;

  if (tgt == "BIN" || tgt == "BIN/CUE") {
    if (chd_type == "dvd") {
      log(job, "[WARN] DVD-type CHD extracted as ISO (BIN/CUE is for CD images)");
      const std::string out = out_path(job, src, ".iso");
      args = {tool, "extractdvd", "-i", src, "-o", out};
    } else {
      const std::string cue_out = out_path(job, src, ".cue");
      const std::string bin_out = out_path(job, src, ".bin");
      args = {tool, "extractcd", "-i", src, "-o", cue_out, "--outputbin",
              bin_out};
    }
  } else {
    const std::string out = out_path(job, src, ".iso");
    args = {tool, chd_type == "dvd" ? "extractdvd" : "extractcd", "-i", src,
            "-o", out};
  }
  log(job, "[CHD EXTRACT] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(args.back())));
  return run_command(job, args);
}

bool Converter::to_cso(ConversionJob& job, const std::string& src) {
  const std::string maxcso = resolver_->resolve("maxcso");
  const std::string target = upper_ascii(job.target_format);
  const bool is_zso = target == "ZSO";
  const bool is_ciso = target == "CISO";
  const std::string out =
      out_path(job, src, is_zso ? ".zso" : (is_ciso ? ".ciso" : ".cso"));
  const unsigned threads = std::max(1u, std::thread::hardware_concurrency());

  std::vector<std::string> args = {maxcso, "--threads=" + std::to_string(threads),
                                   "--block=2048"};
  if (is_zso) {
    args.push_back("--format=zso");
    args.push_back("--use-lz4brute");
  } else if (job.compression == "Max") {
    args.push_back("--use-zopfli");
  } else if (job.compression == "High") {
    args.push_back("--use-zlib");
  }
  args.push_back(src);
  args.push_back("-o");
  args.push_back(out);

  log(job, std::string("[") + (is_zso ? "ZSO" : (is_ciso ? "CISO" : "CSO")) +
               "] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(out)));
  return run_command(job, args);
}

bool Converter::cso_to_iso(ConversionJob& job, const std::string& src) {
  const std::string maxcso = resolver_->resolve("maxcso");
  const std::string out = out_path(job, src, ".iso");
  log(job, "[CSO→ISO] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(out)));
  return run_command(job, {maxcso, "--decompress", src, "-o", out});
}

bool Converter::to_ecm(ConversionJob& job, const std::string& src) {
  const std::string ecm = resolver_->resolve("ecm");
  const std::string out = out_path(job, src, "ecm");
  log(job, "[ECM] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(out)));
  return run_command(job, {ecm, src, out});
}

bool Converter::from_ecm(ConversionJob& job, const std::string& src,
                         const std::string& target) {
  const std::string unecm = resolver_->resolve("unecm");
  const std::string out = out_path(job, src, lower_ascii(target));
  log(job, "[UNECM] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(out)));
  const bool ok = run_command(job, {unecm, src, out});
  if (!ok || !path_exists(from_utf8(out))) return ok;

  const std::string target_ext = lower_ascii(target);
  const std::string actual_ext = lower_ascii(extension_of(out));
  if ((target_ext == "iso" || target_ext == "bin") &&
      actual_ext != target_ext) {
    const std::string renamed = out_path(job, out, target_ext);
    std::error_code ec;
    fs::rename(from_utf8(out), from_utf8(renamed), ec);
    if (!ec) {
      log(job, "[UNECM AUTO-DETECT] Renamed output to: " +
                   basename(from_utf8(renamed)));
    }
  }
  return ok;
}

bool Converter::to_nintool(ConversionJob& job, const std::string& src,
                           const std::string& target) {
  const std::string nintool = resolver_->nintool();
  const std::string out = out_path(job, src, lower_ascii(target));
  std::vector<std::string> args = {nintool, "convert"};
  const std::string tgt = upper_ascii(target);
  if (tgt == "RVZ" || tgt == "WIA") {
    std::string level = "5";
    if (job.compression.rfind("zstd:", 0) == 0) {
      level = job.compression.substr(5);
    } else if (job.compression == "High") {
      level = "15";
    } else if (job.compression == "Max") {
      level = "19";
    }
    args.push_back("-c");
    args.push_back("zstd:" + level);
  }
  args.push_back("-i");
  args.push_back(src);
  args.push_back("-o");
  args.push_back(out);
  log(job, "[" + target + "] " + basename(from_utf8(src)) + " → " +
               basename(from_utf8(out)));
  return run_command(job, args);
}

bool Converter::from_nintool(ConversionJob& job, const std::string& src) {
  const std::string nintool = resolver_->nintool();
  const std::string out = out_path(job, src, ".iso");
  log(job, "[" + upper_ascii(extension_of(src)) + "→ISO] " +
               basename(from_utf8(src)) + " → " + basename(from_utf8(out)));
  return run_command(job, {nintool, "convert", "-i", src, "-o", out});
}

bool Converter::run_command(ConversionJob& job,
                            std::vector<std::string> args) {
  args = clean_command_args(args);
  if (args.empty()) {
    job.error = "Empty command";
    return false;
  }
  const std::string tool = args[0];
  const fs::path tool_path = from_utf8(tool);
  if (tool_path.is_absolute() && !path_exists(tool_path)) {
    job.error = "Tool not found: \"" + basename(tool_path) +
                "\" is missing from the assets folder. Please reinstall "
                "OpenROM or set the tool path manually in Settings.";
    log(job, "  ❌ " + job.error);
    return false;
  }

  std::ostringstream preview;
  preview << "  [CMD]";
  for (size_t i = 0; i < args.size(); ++i) {
    preview << ' ' << (i == 0 ? basename(tool_path) : args[i]);
  }
  log(job, preview.str());

  std::string last_line;
  const std::vector<std::string> rest(args.begin() + 1, args.end());
  const ProcessResult result = run_process(
      tool, rest,
      [&](const std::string& line, bool is_stderr) {
        const std::string trimmed = trim_right(line);
        if (trimmed.empty()) return;
        last_line = trimmed;
        log(job, std::string("  ") + (is_stderr ? "[stderr] " : "") + trimmed);
        const auto pct = parse_progress_line(trimmed);
        if (pct.has_value()) {
          job.progress = std::clamp(*pct, 0.0, 100.0);
          if (progress_callback_) progress_callback_(job, job.progress);
        }
      },
      &stopped_);

  if (!result.started) {
    job.error = result.error.empty() ? "Tool failed to start" : result.error;
    log(job, "  ❌ " + job.error);
    return false;
  }
  if (stopped_.load()) {
    job.error = "Process terminated by user";
    return false;
  }
  if (result.exit_code == 0) {
    log(job, "  ✅ Command executed successfully");
    job.progress = 100.0;
    if (progress_callback_) progress_callback_(job, 100.0);
    return true;
  }

  const std::string details = !result.stderr_tail.empty()
                                  ? trim(result.stderr_tail)
                                  : (last_line.empty() ? "Unknown error"
                                                       : last_line);
  job.error = basename(tool_path) + " failed with exit code " +
              std::to_string(result.exit_code) + ": " + details;
  log(job, "  ❌ " + job.error);
  return false;
}

std::string Converter::out_path(ConversionJob& job, const std::string& src,
                                const std::string& extension) {
  const std::string name =
      get_output_name(basename(from_utf8(src)), extension);
  const std::string out =
      (fs::path(from_utf8(job.output_dir)) / from_utf8(name)).string();
  job.output_paths.push_back(out);
  return out;
}

std::string Converter::auto_cue(ConversionJob& job,
                                const std::string& bin_path) {
  const fs::path bin = from_utf8(bin_path);
  const std::string base = stem_of(bin_path);
  const fs::path cue = fs::weakly_canonical(bin).parent_path() /
                       from_utf8(base + "_auto.cue");
  const std::string mode = detect_bin_mode(bin_path);
  log(job, "[AUTO-CUE] Detected BIN mode: " + mode);
  std::ostringstream content;
  content << "FILE \"" << basename(bin) << "\" BINARY\n";
  content << "  TRACK 01 " << mode << "\n";
  content << "    INDEX 01 00:00:00\n";
  const std::string body = content.str();
  std::ofstream out(cue, std::ios::binary | std::ios::trunc);
  if (!out) {
    log(job, "[WARN] Could not write auto CUE");
    return {};
  }
  out.write(body.data(), static_cast<std::streamsize>(body.size()));
  job.temp_files.push_back(cue.string());
  log(job, "[AUTO-CUE] Generated CUE file: " + basename(cue));
  return cue.string();
}

void Converter::cleanup(ConversionJob& job) {
  for (const auto& file : job.temp_files) {
    std::error_code ec;
    if (fs::exists(from_utf8(file), ec)) {
      fs::remove(from_utf8(file), ec);
      log(job, "[CLEANUP] Removed temp file: " + basename(from_utf8(file)));
    }
  }
}

int64_t Converter::measure_outputs(const ConversionJob& job) const {
  int64_t total = 0;
  for (const auto& path : job.output_paths) {
    total += static_cast<int64_t>(path_size(from_utf8(path)));
  }
  if (total > 0) return total;

  try {
    const std::string base = lower_ascii(stem_of(job.filepath));
    for (const auto& entry : fs::directory_iterator(from_utf8(job.output_dir))) {
      if (!entry.is_regular_file()) continue;
      if (lower_ascii(stem_of(to_utf8(entry.path()))) == base) {
        total += static_cast<int64_t>(path_size(entry.path()));
      }
    }
  } catch (...) {
  }
  return total;
}

}  // namespace openrom
