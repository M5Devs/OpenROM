#include "openrom.h"

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "common.h"
#include "crash_reporting.h"
#include "checksum.h"
#include "detector.h"
#include "hash.h"
#include "modules.h"
#include "organize.h"
#include "presets.h"
#include "sync.h"
#include "compressor.h"
#include "converter.h"
#include "patcher.h"
#include "patch_builder.h"
#include "tools.h"
#include "mame_auditor.h"
#include "renamer.h"
#include "plugin.h"
#include "watch_folder.h"
#include "rom_tools.h"
#include "nlohmann/json.hpp"

namespace {

char* dup_string(const std::string& value) {
  char* out = static_cast<char*>(std::malloc(value.size() + 1));
  if (out) std::memcpy(out, value.c_str(), value.size() + 1);
  return out;
}

void copy_buf(char* destination, size_t size, const std::string& value) {
  if (!destination || size == 0) return;
  const size_t count = std::min(value.size(), size - 1);
  std::memcpy(destination, value.data(), count);
  destination[count] = '\0';
}

std::string join(const std::vector<std::string>& values, const char* separator) {
  std::ostringstream os;
  for (size_t i = 0; i < values.size(); ++i) {
    if (i) os << separator;
    os << values[i];
  }
  return os.str();
}

}  // namespace

namespace {

nlohmann::json scan_result_json(const openrom::RomScanResult& result) {
  return {{"filepath", result.filepath},
          {"filename", result.filename},
          {"crc32", result.crc32},
          {"matched", result.matched},
          {"canonical_name", result.canonical_name},
          {"rom_name", result.rom_name},
          {"dat_source", result.dat_source},
          {"error", result.error},
          {"suggested_filename", result.suggested_filename()}};
}

std::string error_json(const std::string& message) {
  return nlohmann::json{{"error", message}}.dump();
}

struct WatchTask {
  std::unique_ptr<openrom::WatchFolderDaemon> daemon;
  std::thread thread;
  std::atomic<bool> running{false};
  OpenRomLogCallback log_callback = nullptr;
  void* user_data = nullptr;
  std::string error;
};

struct WatchRegistry {
  std::mutex mutex;
  std::map<OpenRomWatchHandle, std::shared_ptr<WatchTask>> tasks;
  std::atomic<OpenRomWatchHandle> next_handle{1};

  ~WatchRegistry() {
    std::vector<std::shared_ptr<WatchTask>> running_tasks;
    {
      std::lock_guard<std::mutex> lock(mutex);
      for (auto& entry : tasks) running_tasks.push_back(entry.second);
      tasks.clear();
    }
    for (const auto& task : running_tasks) task->daemon->stop();
    for (const auto& task : running_tasks)
      if (task->thread.joinable()) task->thread.join();
  }
};

WatchRegistry& watch_registry() {
  static WatchRegistry registry;
  return registry;
}

openrom::SemVer parse_core_version(const char* value) {
  if (value) {
    if (auto parsed = openrom::SemVer::try_parse_loose(value)) return *parsed;
  }
  return openrom::SemVer{3, 9, 0, {}, {}};
}

}  // namespace

extern "C" {

const char* openrom_version(void) { return OPENROM_CORE_VERSION; }

void openrom_free_string(char* value) { std::free(value); }

int openrom_crash_reporting_enabled(void) {
  return openrom::crash_reporting_enabled() ? 1 : 0;
}

void openrom_set_crash_reporting_enabled(int enabled) {
  openrom::set_crash_reporting_enabled(enabled != 0);
}

int openrom_crash_reporting_asked(void) {
  return openrom::crash_reporting_asked() ? 1 : 0;
}

void openrom_set_crash_reporting_asked(int asked) {
  openrom::set_crash_reporting_asked(asked != 0);
}

int openrom_crash_reporting_configured(void) {
  return openrom::crash_reporting_configured() ? 1 : 0;
}

int openrom_init_crash_reporting(void) {
  return openrom::init_crash_reporting() ? 1 : 0;
}

void openrom_shutdown_crash_reporting(void) {
  openrom::shutdown_crash_reporting();
}

const char* openrom_last_error(void) { return openrom::g_last_error.c_str(); }

char* openrom_last_error_copy(void) { return dup_string(openrom::g_last_error); }

void openrom_clear_error(void) { openrom::clear_error(); }

int openrom_detect_file(const char* path, OpenRomFileInfo* out) {
  openrom::clear_error();
  if (!path || !out) {
    openrom::set_error("path and out must not be null");
    return 0;
  }
  try {
    openrom::FileInfo info;
    std::string error;
    if (!openrom::detect_file(path, info, error)) {
      openrom::set_error(error);
      return 0;
    }
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->format, sizeof(out->format), info.format);
    copy_buf(out->platform, sizeof(out->platform), info.platform);
    out->size_bytes = info.size_bytes;
    copy_buf(out->size_str, sizeof(out->size_str), info.size_str);
    out->needs_ecm_decode = info.needs_ecm_decode ? 1 : 0;
    copy_buf(out->paired_cue, sizeof(out->paired_cue), info.paired_cue.value_or(""));
    copy_buf(out->paired_bin, sizeof(out->paired_bin), info.paired_bin.value_or(""));
    copy_buf(out->chd_type, sizeof(out->chd_type), info.chd_type.value_or(""));
    copy_buf(out->valid_targets, sizeof(out->valid_targets),
             join(info.valid_targets, ","));
    copy_buf(out->badge_color, sizeof(out->badge_color), info.badge_color);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  } catch (...) {
    openrom::set_error("Unknown error");
    return 0;
  }
}

char* openrom_detect_file_json(const char* path) {
  openrom::clear_error();
  if (!path) {
    openrom::set_error("path must not be null");
    return dup_string("{\"error\":\"path must not be null\"}");
  }
  try {
    return dup_string(openrom::detect_file_json(path));
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(std::string("{\"error\":\"") + openrom::json_escape(e.what()) + "\"}");
  }
}

char* openrom_detect_folder_json(const char* folder) {
  openrom::clear_error();
  if (!folder) {
    openrom::set_error("folder must not be null");
    return dup_string("{\"error\":\"folder must not be null\"}");
  }
  try {
    return dup_string(openrom::detect_folder_json(folder));
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(std::string("{\"error\":\"") + openrom::json_escape(e.what()) + "\"}");
  }
}

char* openrom_extension(const char* filename) {
  openrom::clear_error();
  if (!filename) {
    openrom::set_error("filename must not be null");
    return dup_string("");
  }
  return dup_string(openrom::get_extension(filename));
}

char* openrom_output_name(const char* input, const char* ext) {
  openrom::clear_error();
  if (!input || !ext) {
    openrom::set_error("input and ext must not be null");
    return dup_string("");
  }
  return dup_string(openrom::get_output_name(input, ext));
}

char* openrom_valid_targets(const char* fmt) {
  openrom::clear_error();
  if (!fmt) {
    openrom::set_error("fmt must not be null");
    return dup_string("");
  }
  return dup_string(join(openrom::get_valid_targets(fmt), ","));
}

char* openrom_command_preview(const char* fmt, const char* target,
                              const char* filename) {
  openrom::clear_error();
  if (!fmt || !target) {
    openrom::set_error("fmt and target must not be null");
    return dup_string("");
  }
  return dup_string(
      openrom::get_command_preview(fmt, target, filename ? filename : "game.iso"));
}

const char* openrom_badge_color(const char* fmt) {
  static thread_local std::string color;
  openrom::clear_error();
  color = openrom::get_badge_color(fmt ? fmt : "UNKNOWN");
  return color.c_str();
}

char* openrom_human_bytes(int64_t size) {
  openrom::clear_error();
  return dup_string(openrom::human_bytes(size));
}

int openrom_hash_file(const char* path, OpenRomHashResult* out) {
  return openrom_hash_file_ex(path, out, nullptr, nullptr);
}

int openrom_hash_file_ex(const char* path, OpenRomHashResult* out,
                         OpenRomProgressCallback cb, void* user_data) {
  openrom::clear_error();
  if (!path || !out) {
    openrom::set_error("path and out must not be null");
    return 0;
  }
  try {
    openrom::HashResult result;
    std::string error;
    if (!openrom::hash_file_impl(path, 1024 * 1024, result, cb, user_data, error)) {
      openrom::set_error(error);
      return 0;
    }
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->crc32, sizeof(out->crc32), result.crc32);
    copy_buf(out->md5, sizeof(out->md5), result.md5);
    copy_buf(out->sha1, sizeof(out->sha1), result.sha1);
    copy_buf(out->sha256, sizeof(out->sha256), result.sha256);
    out->size = result.size;
    copy_buf(out->size_human, sizeof(out->size_human), result.size_human);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

char* openrom_hash_file_json(const char* path) {
  openrom::clear_error();
  if (!path) {
    openrom::set_error("path must not be null");
    return dup_string("{\"error\":\"path must not be null\"}");
  }
  try {
    openrom::HashResult result;
    std::string error;
    if (!openrom::hash_file_impl(path, 1024 * 1024, result, nullptr, nullptr, error)) {
      openrom::set_error(error);
      return dup_string(std::string("{\"error\":\"") + openrom::json_escape(error) + "\"}");
    }
    std::ostringstream os;
    os << "{";
    os << "\"crc32\":" << openrom::json_string(result.crc32) << ",";
    os << "\"md5\":" << openrom::json_string(result.md5) << ",";
    os << "\"sha1\":" << openrom::json_string(result.sha1) << ",";
    os << "\"sha256\":" << openrom::json_string(result.sha256) << ",";
    os << "\"size\":" << result.size << ",";
    os << "\"size_human\":" << openrom::json_string(result.size_human);
    os << "}";
    return dup_string(os.str());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(std::string("{\"error\":\"") + openrom::json_escape(e.what()) + "\"}");
  }
}

int openrom_generate_m3u(const char* const* disc_paths, int disc_count,
                         const char* output_dir, int relative_paths,
                         char* out_path, size_t out_len) {
  openrom::clear_error();
  if (!disc_paths || disc_count <= 0 || !out_path || out_len == 0) {
    openrom::set_error("disc_paths, disc_count and out_path are required");
    return 0;
  }
  try {
    std::vector<std::string> paths;
    paths.reserve(static_cast<size_t>(disc_count));
    for (int i = 0; i < disc_count; ++i) {
      if (!disc_paths[i]) {
        openrom::set_error("disc path must not be null");
        return 0;
      }
      paths.emplace_back(disc_paths[i]);
    }
    const std::string playlist =
        openrom::generate_m3u(paths, output_dir ? output_dir : "",
                              relative_paths != 0);
    copy_buf(out_path, out_len, playlist);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_transform_rom_file(const char* path, const char* output_dir,
                               const char* operation, char* out_path,
                               size_t out_len) {
  openrom::clear_error();
  if (!path || !operation || !out_path || out_len == 0) {
    openrom::set_error("path, operation and out_path are required");
    return 0;
  }
  try {
    const std::string result = openrom::transform_rom_file(
        path, output_dir ? output_dir : "", operation);
    copy_buf(out_path, out_len, result);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_merge_bins(const char* cue_path, const char* output_dir,
                       OpenRomBinMergeResult* out) {
  return openrom_merge_bins_ex(cue_path, output_dir, out, nullptr, nullptr);
}

int openrom_merge_bins_ex(const char* cue_path, const char* output_dir,
                          OpenRomBinMergeResult* out,
                          OpenRomProgressCallback cb, void* user_data) {
  openrom::clear_error();
  if (!cue_path || !out) {
    openrom::set_error("cue_path and out must not be null");
    return 0;
  }
  try {
    const auto result = openrom::merge_bins(cue_path, output_dir ? output_dir : "",
                                            cb, user_data);
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->merged_bin_path, sizeof(out->merged_bin_path),
             result.merged_bin_path);
    copy_buf(out->merged_cue_path, sizeof(out->merged_cue_path),
             result.merged_cue_path);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

char* openrom_detect_bin_mode(const char* bin_path) {
  openrom::clear_error();
  if (!bin_path) {
    openrom::set_error("bin_path must not be null");
    return dup_string("");
  }
  try {
    return dup_string(openrom::detect_bin_mode(bin_path));
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string("");
  }
}

int openrom_generate_cue(const char* bin_path, const char* output_dir,
                         char* out_path, size_t out_len) {
  openrom::clear_error();
  if (!bin_path) {
    openrom::set_error("bin_path must not be null");
    return 0;
  }
  try {
    const std::string path =
        openrom::generate_cue(bin_path, output_dir ? output_dir : "");
    copy_buf(out_path, out_len, path);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_detect_header(const char* path, OpenRomHeaderInfo* out) {
  openrom::clear_error();
  if (!path || !out) {
    openrom::set_error("path and out must not be null");
    return -1;
  }
  try {
    const auto info = openrom::detect_header(path);
    if (!info) return 0;
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->system, sizeof(out->system), info->system);
    out->header_size = info->header_size;
    out->has_header = info->has_header ? 1 : 0;
    copy_buf(out->confidence, sizeof(out->confidence), info->confidence);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return -1;
  }
}

int openrom_remove_header(const char* path, const char* output_dir, int backup,
                          char* out_path, size_t out_len) {
  openrom::clear_error();
  if (!path) {
    openrom::set_error("path must not be null");
    return 0;
  }
  try {
    const std::string clean =
        openrom::remove_header(path, output_dir ? output_dir : "", backup != 0);
    copy_buf(out_path, out_len, clean);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_add_header(const char* path, const char* output_dir,
                       const char* header_type, int backup, char* out_path,
                       size_t out_len) {
  openrom::clear_error();
  if (!path || !header_type) {
    openrom::set_error("path and header_type must not be null");
    return 0;
  }
  try {
    const std::string result = openrom::add_header(
        path, output_dir ? output_dir : "", header_type, backup != 0);
    copy_buf(out_path, out_len, result);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_fix_checksum(const char* path, const char* output_dir,
                         const char* system, int backup,
                         OpenRomChecksumResult* out) {
  openrom::clear_error();
  if (!path || !out) {
    openrom::set_error("path and out must not be null");
    return 0;
  }
  try {
    const openrom::ChecksumFixResult result = openrom::fix_checksum_file(
        path, output_dir ? output_dir : "", system ? system : "", backup != 0);
    std::memset(out, 0, sizeof(*out));
    out->fixed = result.fixed ? 1 : 0;
    out->changed = result.changed ? 1 : 0;
    copy_buf(out->system, sizeof(out->system), result.system);
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!result.error.empty()) {
      openrom::set_error(result.error);
      return 0;
    }
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_patch_chain(const char* rom_path, const char* const* patch_paths,
                        int patch_count, const char* output_path,
                        const OpenRomPatchChainOptions* options,
                        OpenRomPatchChainResult* out) {
  openrom::clear_error();
  if (!rom_path || !output_path || !patch_paths || patch_count <= 0 || !out) {
    openrom::set_error(
        "rom_path, output_path, patch_paths, patch_count and out are required");
    return 0;
  }
  try {
    openrom::PatchChainOptions opts;
    if (options) {
      opts.ignore_checksum = options->ignore_checksum != 0;
      opts.overwrite = options->overwrite != 0;
      opts.fix_checksum = options->fix_checksum != 0;
      if (options->header_mode) opts.header_mode = options->header_mode;
      if (options->checksum_system) opts.checksum_system = options->checksum_system;
    }
    std::vector<std::string> patches;
    patches.reserve(static_cast<size_t>(patch_count));
    for (int i = 0; i < patch_count; ++i) {
      if (!patch_paths[i]) {
        openrom::set_error("patch path must not be null");
        return 0;
      }
      patches.emplace_back(patch_paths[i]);
    }
    const openrom::PatchChainResult result =
        openrom::patch_chain(rom_path, patches, output_path, opts, nullptr);
    std::memset(out, 0, sizeof(*out));
    out->success = result.success ? 1 : 0;
    copy_buf(out->format, sizeof(out->format), result.format);
    copy_buf(out->output_path, sizeof(out->output_path), result.output_path);
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!result.success) {
      openrom::set_error(result.error);
      return 0;
    }
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_trim_nds(const char* path, const char* output_dir, int untrim,
                     OpenRomNdsTrimResult* out) {
  openrom::clear_error();
  if (!path || !out) {
    openrom::set_error("path and out must not be null");
    return 0;
  }
  try {
    const auto result = openrom::trim_nds(path, output_dir ? output_dir : "",
                                          untrim != 0);
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->output_path, sizeof(out->output_path), result.output_path);
    out->original_size = result.original_size;
    out->trimmed_size = result.trimmed_size;
    out->was_trimmed = result.was_trimmed ? 1 : 0;
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!result.error.empty()) openrom::set_error(result.error);
    return result.error.empty() ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

char* openrom_presets_json(void) {
  openrom::clear_error();
  const std::string json = openrom::emulator_presets_json();
  char* out = static_cast<char*>(std::malloc(json.size() + 1));
  if (!out) {
    openrom::set_error("out of memory");
    return nullptr;
  }
  std::memcpy(out, json.c_str(), json.size() + 1);
  return out;
}

char* openrom_preset_plan_json(const char* preset, const char* platform,
                               const char* input_format, int disc_count) {
  openrom::clear_error();
  const std::string json = openrom::preset_plan_json(
      preset ? preset : "", platform ? platform : "",
      input_format ? input_format : "", disc_count);
  char* out = static_cast<char*>(std::malloc(json.size() + 1));
  if (!out) {
    openrom::set_error("out of memory");
    return nullptr;
  }
  std::memcpy(out, json.c_str(), json.size() + 1);
  return out;
}

int openrom_resolve_preset(const char* preset, const char* platform,
                           const char* input_format, int disc_count,
                           OpenRomPresetPlan* out) {
  openrom::clear_error();
  if (!out) {
    openrom::set_error("out must not be null");
    return 0;
  }
  const openrom::PresetPlan plan = openrom::plan_emulator_preset(
      preset ? preset : "", platform ? platform : "",
      input_format ? input_format : "", disc_count);
  std::memset(out, 0, sizeof(*out));
  out->known = plan.known ? 1 : 0;
  copy_buf(out->target_format, sizeof(out->target_format),
           plan.target_format);
  copy_buf(out->compression, sizeof(out->compression), plan.compression);
  copy_buf(out->media, sizeof(out->media), plan.media);
  copy_buf(out->frontend, sizeof(out->frontend), plan.frontend);
  out->auto_m3u = plan.auto_m3u ? 1 : 0;
  out->copy_original = plan.copy_original ? 1 : 0;
  copy_buf(out->explanation, sizeof(out->explanation), plan.explanation);
  if (!plan.known) {
    openrom::set_error(plan.explanation);
    return 0;
  }
  return 1;
}

char* openrom_sync_handheld_json(const OpenRomSyncOptions* options) {
  openrom::clear_error();
  if (!options || !options->source_folder || !options->target_folder) {
    openrom::set_error("source_folder and target_folder must not be null");
    return nullptr;
  }
  try {
    openrom::SyncOptions sync;
    sync.source_folder = options->source_folder;
    sync.target_folder = options->target_folder;
    if (options->frontend) sync.frontend = options->frontend;
    if (options->preset) sync.preset = options->preset;
    sync.prefer_retroachievements =
        options->prefer_retroachievements != 0;
    sync.verify_after = options->verify_after != 0;
    sync.delete_source = options->delete_source != 0;
    sync.dry_run = options->dry_run != 0;
    for (int i = 0; i < options->preferred_path_count; ++i) {
      if (options->preferred_paths && options->preferred_paths[i]) {
        sync.preferred_paths.push_back(options->preferred_paths[i]);
      }
    }
    const openrom::SyncResult result = openrom::sync_handheld(sync);
    if (!result.success) openrom::set_error(result.error);
    const std::string json = openrom::sync_result_json(result);
    char* out = static_cast<char*>(std::malloc(json.size() + 1));
    if (!out) {
      openrom::set_error("out of memory");
      return nullptr;
    }
    std::memcpy(out, json.c_str(), json.size() + 1);
    return out;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return nullptr;
  }
}

char* openrom_organize_list_presets_json(void) {
  openrom::clear_error();
  try {
    const auto presets = openrom::list_frontend_presets();
    std::ostringstream os;
    os << "[";
    for (size_t i = 0; i < presets.size(); ++i) {
      if (i) os << ",";
      os << "\"" << presets[i] << "\"";
    }
    os << "]";
    return dup_string(os.str());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string("");
  }
}

int openrom_organize_folder(const char* frontend, const char* source_folder,
                            const char* output_root, int dry_run,
                            OpenRomOrganizeResult* out) {
  openrom::clear_error();
  if (!frontend || !source_folder || !output_root || !out) {
    openrom::set_error("frontend, source_folder, output_root and out must not be null");
    return 0;
  }
  try {
    const auto result = openrom::organize_folder(frontend, source_folder,
                                                 output_root, dry_run != 0);
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->frontend, sizeof(out->frontend), result.frontend);
    copy_buf(out->source_folder, sizeof(out->source_folder), result.source_folder);
    copy_buf(out->output_root, sizeof(out->output_root), result.output_root);
    out->dry_run = result.dry_run ? 1 : 0;
    out->organized = result.organized;
    out->skipped = result.skipped;
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!result.error.empty()) openrom::set_error(result.error);
    return result.error.empty() ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_convert_with_log(const char* input, const char* output_dir,
                             const OpenRomConversionOptions* options,
                             OpenRomConversionResult* out,
                             OpenRomProgressCallback cb,
                             OpenRomLogCallback log_cb, void* user_data) {
  openrom::clear_error();
  if (!input || !output_dir || !out) {
    openrom::set_error("input, output_dir and out must not be null");
    return 0;
  }
  try {
    openrom::ConversionJob job;
    job.filepath = input;
    job.output_dir = output_dir;
    if (options) {
      if (options->target_format) job.target_format = options->target_format;
      if (options->compression) job.compression = options->compression;
      if (options->force_platform) job.force_platform = options->force_platform;
      if (options->media) job.media = options->media;
      if (options->audio_codec) job.audio_codec = options->audio_codec;
      job.verify = options->verify != 0;
      job.verify_after = options->verify_after != 0;
      job.delete_source = options->delete_source != 0;
      job.simd = options->simd != 0;
    }
    openrom::Converter converter(
        nullptr,
        [log_cb, user_data](const std::string& line) {
          if (log_cb) log_cb(line.c_str(), user_data);
        },
        [cb, user_data](openrom::ConversionJob&, double percent) {
          if (cb) cb(percent, user_data);
        });
    const bool ok = converter.convert(job);
    std::memset(out, 0, sizeof(*out));
    out->success = ok ? 1 : 0;
    out->original_size = job.original_size;
    out->output_size = job.output_size;
    copy_buf(out->error, sizeof(out->error), job.error);
    if (!ok) openrom::set_error(job.error);
    return ok ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_convert(const char* input, const char* output_dir,
                    const OpenRomConversionOptions* options,
                    OpenRomConversionResult* out, OpenRomProgressCallback cb,
                    void* user_data) {
  return openrom_convert_with_log(input, output_dir, options, out, cb, nullptr,
                                  user_data);
}

int openrom_patch(const char* patch_path, const char* rom_path,
                  const char* output_path, int ignore_checksum,
                  OpenRomPatchResult* out) {
  openrom::clear_error();
  if (!patch_path || !rom_path || !output_path || !out) {
    openrom::set_error("patch_path, rom_path, output_path and out must not be null");
    return 0;
  }
  try {
    const openrom::PatchResult result =
        openrom::apply_patch(patch_path, rom_path, output_path,
                             ignore_checksum != 0);
    std::memset(out, 0, sizeof(*out));
    out->success = result.success ? 1 : 0;
    copy_buf(out->format, sizeof(out->format), result.report.format);
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!result.success) openrom::set_error(result.error);
    return result.success ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_build_patch(const char* original_path, const char* modified_path,
                        const char* output_path, const char* format,
                        const char* description, int image_type,
                        OpenRomPatchBuildResult* out,
                        OpenRomProgressCallback cb, void* user_data) {
  openrom::clear_error();
  if (!original_path || !modified_path || !output_path || !format || !out) {
    openrom::set_error(
        "original_path, modified_path, output_path, format and out must not be null");
    return 0;
  }
  try {
    openrom::PatchBuildOptions options;
    if (description && *description) options.description = description;
    options.image_type = image_type;
    openrom::PatchBuildResult result;
    const bool ok = openrom::build_patch(
        original_path, modified_path, output_path, format, options, result,
        reinterpret_cast<openrom::PatchBuildProgress>(cb), user_data);
    std::memset(out, 0, sizeof(*out));
    out->success = ok ? 1 : 0;
    copy_buf(out->format, sizeof(out->format), result.format);
    copy_buf(out->output_path, sizeof(out->output_path), result.output_path);
    copy_buf(out->manifest_path, sizeof(out->manifest_path),
             result.manifest_path);
    out->output_size = result.output_size;
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!ok) openrom::set_error(result.error);
    return ok ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

char* openrom_patch_format(const char* patch_path) {
  openrom::clear_error();
  if (!patch_path) {
    openrom::set_error("patch_path must not be null");
    return dup_string("");
  }
  return dup_string(openrom::patch_format_for_path(patch_path));
}

char* openrom_build_patch_batch(const char* original_path,
                                const char* const* modified_paths, int count,
                                const char* output_dir, const char* format,
                                const char* description, int image_type,
                                OpenRomProgressCallback cb, void* user_data) {
  openrom::clear_error();
  if (!original_path || !modified_paths || count <= 0 || !output_dir ||
      !format) {
    openrom::set_error(
        "original_path, modified_paths, count, output_dir and format are required");
    return nullptr;
  }
  try {
    std::vector<std::string> modified;
    modified.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
      if (!modified_paths[i]) {
        openrom::set_error("modified path must not be null");
        return nullptr;
      }
      modified.emplace_back(modified_paths[i]);
    }
    openrom::PatchBuildOptions options;
    if (description && *description) options.description = description;
    options.image_type = image_type;
    openrom::PatchBuildBatchResult result;
    openrom::build_patch_batch(
        original_path, modified, output_dir, format, options, result,
        reinterpret_cast<openrom::PatchBuildProgress>(cb), user_data);
    nlohmann::json items = nlohmann::json::array();
    for (const auto& item : result.items) {
      items.push_back(nlohmann::json{{"modified_path", item.modified_path},
                                     {"success", item.result.success},
                                     {"format", item.result.format},
                                     {"output_path", item.result.output_path},
                                     {"manifest_path", item.result.manifest_path},
                                     {"output_size", item.result.output_size},
                                     {"error", item.result.error}});
    }
    nlohmann::json payload{{"success", result.success},
                           {"built", result.built},
                           {"failed", result.failed},
                           {"error", result.error},
                           {"items", items}};
    if (!result.success && !result.error.empty()) {
      openrom::set_error(result.error);
    }
    return dup_string(payload.dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return nullptr;
  }
}

int openrom_is_supported_patch(const char* patch_path) {
  if (!patch_path) return 0;
  return openrom::is_supported_patch(patch_path) ? 1 : 0;
}

int openrom_compress(const char* input, const char* output_dir,
                     const char* format, const char* level, int delete_source,
                     OpenRomCompressionResult* out, OpenRomProgressCallback cb,
                     void* user_data) {
  openrom::clear_error();
  if (!input || !output_dir || !out) {
    openrom::set_error("input, output_dir and out must not be null");
    return 0;
  }
  try {
    openrom::CompressionJob job;
    job.filepath = input;
    job.output_dir = output_dir;
    if (format) job.format = format;
    if (level) job.level = level;
    job.delete_source = delete_source != 0;
    openrom::Compressor compressor(
        nullptr, nullptr,
        [cb, user_data](openrom::CompressionJob&, double percent) {
          if (cb) cb(percent, user_data);
        });
    const bool ok = compressor.compress(job);
    std::memset(out, 0, sizeof(*out));
    out->success = ok ? 1 : 0;
    copy_buf(out->error, sizeof(out->error), job.error);
    if (!ok) openrom::set_error(job.error);
    return ok ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_extract_archive(const char* archive, const char* output_dir,
                            int delete_source, OpenRomCompressionResult* out,
                            OpenRomProgressCallback cb, void* user_data) {
  openrom::clear_error();
  if (!archive || !output_dir || !out) {
    openrom::set_error("archive, output_dir and out must not be null");
    return 0;
  }
  try {
    openrom::CompressionJob job;
    job.filepath = archive;
    job.output_dir = output_dir;
    job.format = "extract";
    job.delete_source = delete_source != 0;
    openrom::Compressor compressor(
        nullptr, nullptr,
        [cb, user_data](openrom::CompressionJob&, double percent) {
          if (cb) cb(percent, user_data);
        });
    const bool ok = compressor.extract(job);
    std::memset(out, 0, sizeof(*out));
    out->success = ok ? 1 : 0;
    copy_buf(out->error, sizeof(out->error), job.error);
    if (!ok) openrom::set_error(job.error);
    return ok ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

char* openrom_tool_path(const char* tool) {
  openrom::clear_error();
  if (!tool) {
    openrom::set_error("tool must not be null");
    return dup_string("");
  }
  try {
    return dup_string(openrom::ToolResolver().resolve(tool));
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string("");
  }
}

int openrom_tool_simd_available(void) {
  try {
    return openrom::ToolResolver().simd_available() ? 1 : 0;
  } catch (...) {
    return 0;
  }
}


char* openrom_mame_dat_json(const char* dat_path) {
  openrom::clear_error();
  if (!dat_path) {
    openrom::set_error("dat_path must not be null");
    return dup_string(error_json("dat_path must not be null"));
  }
  openrom::MameDat dat;
  std::string error;
  try {
    if (!openrom::parse_mame_dat(dat_path, dat, error)) {
      openrom::set_error(error);
      return dup_string(error_json(error));
    }
    return dup_string(dat.to_json().dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_mame_audit_json(const char* dat_path, const char* folder,
                              int verify_crc, int report_missing_sets,
                              int only_present_sets, int include_bios_sets) {
  openrom::clear_error();
  if (!dat_path || !folder) {
    openrom::set_error("dat_path and folder must not be null");
    return dup_string(error_json("dat_path and folder must not be null"));
  }
  try {
    openrom::MameAuditOptions options;
    options.verify_crc = verify_crc != 0;
    options.report_missing_sets = report_missing_sets != 0;
    options.only_present_sets = only_present_sets != 0;
    options.include_bios_sets = include_bios_sets != 0;
    openrom::MameAuditReport report;
    std::string error;
    if (!openrom::audit_mame_collection(dat_path, folder, options, report,
                                        error)) {
      openrom::set_error(error);
      return dup_string(error_json(error));
    }
    return dup_string(report.to_json().dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_dat_header_json(const char* dat_path) {
  openrom::clear_error();
  if (!dat_path) {
    openrom::set_error("dat_path must not be null");
    return dup_string(error_json("dat_path must not be null"));
  }
  openrom::DatHeaderInfo header;
  std::string error;
  try {
    if (!openrom::read_dat_header(dat_path, header, error)) {
      openrom::set_error(error);
      return dup_string(error_json(error));
    }
    return dup_string(nlohmann::json{{"name", header.name},
                                     {"source", header.source},
                                     {"game_count", header.game_count},
                                     {"url", header.url}}
                          .dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_rom_scan_json(const char* folder, const char* const* dat_paths,
                            int dat_count) {
  openrom::clear_error();
  if (!folder || dat_count < 0 || (dat_count > 0 && !dat_paths)) {
    openrom::set_error("folder and dat_paths must be valid");
    return dup_string(error_json("folder and dat_paths must be valid"));
  }
  try {
    std::vector<std::string> paths;
    for (int i = 0; i < dat_count; ++i) {
      if (dat_paths[i]) paths.push_back(dat_paths[i]);
    }
    std::vector<openrom::RomScanResult> results;
    std::string error;
    if (!openrom::scan_folder(folder, paths, results, error)) {
      openrom::set_error(error);
      return dup_string(error_json(error));
    }
    nlohmann::json files = nlohmann::json::array();
    int matched = 0;
    for (const auto& result : results) {
      if (result.matched) ++matched;
      files.push_back(scan_result_json(result));
    }
    return dup_string(nlohmann::json{{"files", files},
                                     {"total", results.size()},
                                     {"matched", matched},
                                     {"unmatched",
                                      static_cast<int>(results.size()) - matched}}
                          .dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_rename_roms_json(const char* scan_json, int dry_run) {
  openrom::clear_error();
  if (!scan_json) {
    openrom::set_error("scan_json must not be null");
    return dup_string(error_json("scan_json must not be null"));
  }
  try {
    const auto parsed = nlohmann::json::parse(scan_json);
    std::vector<openrom::RomScanResult> results;
    if (parsed.contains("files") && parsed["files"].is_array()) {
      for (const auto& item : parsed["files"]) {
        openrom::RomScanResult result;
        result.filepath = item.value("filepath", "");
        result.filename = item.value("filename", "");
        result.crc32 = item.value("crc32", "");
        result.matched = item.value("matched", false);
        result.canonical_name = item.value("canonical_name", "");
        result.rom_name = item.value("rom_name", "");
        result.dat_source = item.value("dat_source", "");
        result.error = item.value("error", "");
        results.push_back(std::move(result));
      }
    }
    const auto renames = openrom::rename_roms(results, dry_run != 0);
    nlohmann::json list = nlohmann::json::array();
    int success = 0;
    for (const auto& rename : renames) {
      if (rename.success) ++success;
      list.push_back({{"original_path", rename.original_path},
                      {"new_path", rename.new_path},
                      {"success", rename.success},
                      {"error", rename.error}});
    }
    return dup_string(nlohmann::json{{"dry_run", dry_run != 0},
                                     {"renames", list},
                                     {"success_count", success},
                                     {"failed_count",
                                      static_cast<int>(renames.size()) - success}}
                          .dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_1g1r_json(const char* folder, const char* region_priority_csv,
                        int dry_run, int move_duplicates) {
  openrom::clear_error();
  if (!folder) {
    openrom::set_error("folder must not be null");
    return dup_string(error_json("folder must not be null"));
  }
  try {
    std::vector<std::string> priority;
    if (region_priority_csv && *region_priority_csv) {
      std::stringstream stream(region_priority_csv);
      std::string part;
      while (std::getline(stream, part, ',')) {
        priority.push_back(openrom::trim(part));
      }
    }
    openrom::OneGOneRSummary summary;
    std::string error;
    if (!openrom::filter_1g1r(folder, priority, dry_run != 0,
                              move_duplicates != 0, summary, error)) {
      openrom::set_error(error);
      return dup_string(error_json(error));
    }
    return dup_string(summary.to_json().dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_init_json(const char* target_dir, const char* name,
                               const char* id, const char* category,
                               const char* core_version) {
  openrom::clear_error();
  if (!target_dir) {
    openrom::set_error("target_dir must not be null");
    return dup_string(error_json("target_dir must not be null"));
  }
  try {
    openrom::OrplugBuilder builder(parse_core_version(core_version));
    const auto result = builder.init(
        target_dir, name ? name : "", id ? id : "", category ? category : "");
    nlohmann::json json{{"success", result.success},
                        {"error", result.error},
                        {"warnings", result.warnings},
                        {"output_path", result.output_path}};
    if (result.manifest) json["manifest"] = result.manifest->to_json();
    return dup_string(json.dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_validate_json(const char* path, const char* core_version) {
  openrom::clear_error();
  if (!path) {
    openrom::set_error("path must not be null");
    return dup_string(error_json("path must not be null"));
  }
  try {
    openrom::OrplugBuilder builder(parse_core_version(core_version));
    const auto result = builder.validate(path);
    return dup_string(result.to_json().dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_pack_json(const char* source_dir, const char* output_path,
                               const char* core_version) {
  openrom::clear_error();
  if (!source_dir) {
    openrom::set_error("source_dir must not be null");
    return dup_string(error_json("source_dir must not be null"));
  }
  try {
    openrom::OrplugBuilder builder(parse_core_version(core_version));
    const auto result =
        builder.pack(source_dir, output_path ? output_path : "");
    nlohmann::json json{{"success", result.success},
                        {"error", result.error},
                        {"warnings", result.warnings},
                        {"output_path", result.output_path},
                        {"archive_sha256", result.archive_sha256},
                        {"archive_size", result.archive_size}};
    if (result.manifest) json["manifest"] = result.manifest->to_json();
    if (result.marketplace_entry) json["marketplace_entry"] = *result.marketplace_entry;
    return dup_string(json.dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_list_json(const char* plugins_dir,
                               const char* core_version) {
  openrom::clear_error();
  if (!plugins_dir) {
    openrom::set_error("plugins_dir must not be null");
    return dup_string(error_json("plugins_dir must not be null"));
  }
  try {
    const openrom::SemVer core = parse_core_version(core_version);
    const openrom::fs::path root = openrom::from_utf8(plugins_dir);
    std::error_code ec;
    std::vector<openrom::fs::path> dirs;
    if (openrom::fs::is_directory(root, ec)) {
      for (const auto& entry : openrom::fs::directory_iterator(root, ec)) {
        if (entry.is_directory(ec)) dirs.push_back(entry.path());
      }
    }
    std::sort(dirs.begin(), dirs.end());
    nlohmann::json plugins = nlohmann::json::array();
    for (const auto& dir : dirs) {
      const auto manifest_path = openrom::find_plugin_manifest(dir);
      if (manifest_path.empty()) continue;
      std::ifstream in(manifest_path, std::ios::binary);
      if (!in) continue;
      try {
        auto manifest =
            openrom::PluginManifest::from_json(nlohmann::json::parse(in));
        std::string ui_error;
        if (!manifest.load_ui_from_directory(openrom::to_utf8(dir), ui_error)) {
          continue;
        }
        if (!manifest.validate().empty()) continue;
        if (manifest.min_core_version && core < *manifest.min_core_version) {
          continue;
        }
        plugins.push_back(manifest.to_json());
      } catch (...) {
      }
    }
    return dup_string(nlohmann::json{{"plugins", plugins},
                                     {"count", plugins.size()}}
                          .dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_install_json(
    const char* archive_path, const char* plugins_dir,
    const char* expected_sha256, const char* expected_id,
    const char* expected_version, const char* core_version) {
  openrom::clear_error();
  if (!archive_path || !plugins_dir) {
    openrom::set_error("archive_path and plugins_dir must not be null");
    return dup_string(error_json("archive_path and plugins_dir must not be null"));
  }
  try {
    openrom::PluginInstaller installer(
        plugins_dir, parse_core_version(core_version));
    std::optional<openrom::SemVer> version;
    if (expected_version && *expected_version) {
      version = openrom::SemVer::try_parse_loose(expected_version);
    }
    const auto result = installer.install_from_archive(
        archive_path, expected_sha256 ? expected_sha256 : "",
        expected_id ? expected_id : "", version);
    nlohmann::json json{{"success", result.success}, {"error", result.error}};
    if (result.manifest) json["manifest"] = result.manifest->to_json();
    return dup_string(json.dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_uninstall_json(const char* plugins_dir,
                                    const char* plugin_id) {
  openrom::clear_error();
  if (!plugins_dir || !plugin_id) {
    openrom::set_error("plugins_dir and plugin_id must not be null");
    return dup_string(error_json("plugins_dir and plugin_id must not be null"));
  }
  try {
    std::error_code ec;
    const openrom::fs::path target =
        openrom::from_utf8(plugins_dir) / openrom::from_utf8(plugin_id);
    if (!openrom::fs::exists(target, ec)) {
      return dup_string(nlohmann::json{{"success", false},
                                       {"error", "Plugin not found"}}
                            .dump());
    }
    openrom::fs::remove_all(target, ec);
    return dup_string(nlohmann::json{{"success", !ec},
                                     {"error", ec ? ec.message() : ""}}
                          .dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_run_json(
    const char* plugins_dir, const char* plugin_id, const char* from,
    const char* to, const char* input_path, const char* output_dir,
    const char* cue_path) {
  openrom::clear_error();
  if (!plugins_dir || !plugin_id || !from || !to || !input_path || !output_dir) {
    openrom::set_error("plugins_dir, plugin_id, from, to, input_path and output_dir must not be null");
    return dup_string(error_json(
        "plugins_dir, plugin_id, from, to, input_path and output_dir must not be null"));
  }
  try {
    const openrom::fs::path manifest_path =
        openrom::from_utf8(plugins_dir) / openrom::from_utf8(plugin_id) /
        "plugin.json";
    std::ifstream in(manifest_path, std::ios::binary);
    if (!in) {
      openrom::set_error("Plugin not found");
      return dup_string(error_json("Plugin not found"));
    }
    const auto manifest =
        openrom::PluginManifest::from_json(nlohmann::json::parse(in));
    openrom::RegisteredConversion conversion;
    conversion.plugin_id = manifest.id;
    conversion.from = openrom::upper_ascii(from);
    conversion.to = openrom::upper_ascii(to);
    conversion.manifest = manifest;
    for (const auto& action : manifest.actions) {
      for (const auto& route : action.routes) {
        if (openrom::upper_ascii(route.from) == conversion.from &&
            openrom::upper_ascii(route.to) == conversion.to) {
          conversion.action_id = action.id;
          break;
        }
      }
      if (!conversion.action_id.empty()) break;
    }
    const openrom::PluginExecution* execution =
        conversion.action_id.empty()
            ? (manifest.has_execution ? &manifest.execution : nullptr)
            : &manifest.find_action(conversion.action_id)->execution;
    if (execution) {
      if (const auto env = execution->current_environment()) {
        conversion.executable_rel_path = env->executable;
      }
    }
    const std::string output_path =
        openrom::to_utf8(openrom::from_utf8(output_dir) /
                         (openrom::from_utf8(input_path).stem().string() + "." +
                          openrom::lower_ascii(to)));
    openrom::PluginExecutor executor(plugins_dir);
    const auto result = executor.run(
        conversion, input_path, output_path, output_dir,
        cue_path ? cue_path : "", nullptr, nullptr);
    return dup_string(nlohmann::json{{"success", result.success},
                                     {"exit_code", result.exit_code},
                                     {"error", result.error},
                                     {"output_path", output_path}}
                          .dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

char* openrom_plugin_inspect_json(const char* plugins_dir,
                                   const char* plugin_id) {
  openrom::clear_error();
  if (!plugins_dir || !plugin_id) {
    openrom::set_error("plugins_dir and plugin_id must not be null");
    return dup_string(error_json("plugins_dir and plugin_id must not be null"));
  }
  try {
    const openrom::fs::path plugin_dir =
        openrom::from_utf8(plugins_dir) / openrom::from_utf8(plugin_id);
    openrom::fs::path manifest_path = openrom::find_plugin_manifest(plugin_dir);
    if (manifest_path.empty()) {
      manifest_path = plugin_dir / (std::string(plugin_id) + ".plugin.json");
    }
    std::ifstream in(manifest_path, std::ios::binary);
    if (!in) {
      openrom::set_error("Plugin not found");
      return dup_string(error_json("Plugin not found"));
    }
    openrom::PluginManifest manifest = openrom::PluginManifest::from_json(
        nlohmann::json::parse(in));
    std::string ui_error;
    if (!manifest.load_ui_from_directory(openrom::to_utf8(plugin_dir),
                                         ui_error)) {
      openrom::set_error(ui_error);
      return dup_string(nlohmann::json{{"success", false},
                                       {"error", ui_error}}
                            .dump());
    }
    const auto errors = manifest.validate();
    if (!errors.empty()) {
      const std::string message = join(errors, "; ");
      openrom::set_error(message);
      return dup_string(nlohmann::json{{"success", false},
                                       {"error", message},
                                       {"errors", errors}}
                            .dump());
    }
    nlohmann::json actions = nlohmann::json::array();
    for (const auto& action : manifest.actions) actions.push_back(action.to_json());
    nlohmann::json json{{"success", true},
                        {"manifest", manifest.to_json()},
                        {"actions", actions}};
    if (manifest.ui) json["ui"] = manifest.ui->to_json();
    return dup_string(json.dump());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(error_json(e.what()));
  }
}

int openrom_semver_compare(const char* a, const char* b) {
  const auto left = openrom::SemVer::try_parse_loose(a ? a : "");
  const auto right = openrom::SemVer::try_parse_loose(b ? b : "");
  if (!left || !right) return OPENROM_SEMVER_INVALID;
  return left->compare(*right);
}

int openrom_plugin_is_compatible(const char* core_version,
                                 const char* min_core_version) {
  if (!min_core_version || !*min_core_version) return 1;
  const auto minimum = openrom::SemVer::try_parse_loose(min_core_version);
  if (!minimum) return 0;
  const openrom::SemVer core = parse_core_version(core_version);
  return core >= *minimum ? 1 : 0;
}

int openrom_run_plugin_action(const char* plugins_dir, const char* plugin_id,
                              const char* action_id, const char* fields_json,
                              const char* output_dir,
                              OpenRomPluginActionResult* out,
                              OpenRomProgressCallback cb,
                              OpenRomLogCallback log_cb, void* user_data) {
  openrom::clear_error();
  if (!plugins_dir || !plugin_id || !action_id || !out) {
    openrom::set_error(
        "plugins_dir, plugin_id, action_id and out must not be null");
    return 0;
  }
  std::memset(out, 0, sizeof(*out));
  try {
    const openrom::fs::path plugin_dir =
        openrom::from_utf8(plugins_dir) / openrom::from_utf8(plugin_id);
    openrom::fs::path manifest_path = openrom::find_plugin_manifest(plugin_dir);
    if (manifest_path.empty()) {
      manifest_path = plugin_dir / (std::string(plugin_id) + ".plugin.json");
    }
    std::ifstream in(manifest_path, std::ios::binary);
    if (!in) {
      openrom::set_error("Plugin not found");
      copy_buf(out->error, sizeof(out->error), "Plugin not found");
      return 0;
    }
    openrom::PluginManifest manifest = openrom::PluginManifest::from_json(
        nlohmann::json::parse(in));
    std::string ui_error;
    if (!manifest.load_ui_from_directory(openrom::to_utf8(plugin_dir),
                                         ui_error)) {
      openrom::set_error(ui_error);
      copy_buf(out->error, sizeof(out->error), ui_error);
      return 0;
    }
    const auto errors = manifest.validate();
    if (!errors.empty()) {
      const std::string message = join(errors, "; ");
      openrom::set_error(message);
      copy_buf(out->error, sizeof(out->error), message);
      return 0;
    }

    openrom::PluginFieldValues fields;
    if (fields_json && *fields_json) {
      const nlohmann::json raw = nlohmann::json::parse(fields_json);
      if (!raw.is_object()) {
        throw std::runtime_error("fields_json must be a JSON object.");
      }
      for (const auto& [key, value] : raw.items()) {
        std::vector<std::string> values;
        if (value.is_array()) {
          for (const auto& item : value) {
            if (item.is_string()) values.push_back(item.get<std::string>());
            else if (item.is_boolean()) values.push_back(item.get<bool>() ? "true" : "false");
            else if (item.is_number()) values.push_back(item.dump());
            else throw std::runtime_error("Field \"" + key +
                                          "\" contains an unsupported value.");
          }
        } else if (value.is_string()) {
          values.push_back(value.get<std::string>());
        } else if (value.is_boolean()) {
          values.push_back(value.get<bool>() ? "true" : "false");
        } else if (value.is_number()) {
          values.push_back(value.dump());
        } else if (!value.is_null()) {
          throw std::runtime_error("Field \"" + key +
                                   "\" contains an unsupported value.");
        }
        fields[key] = std::move(values);
      }
    }

    const auto on_log = [&](const std::string& line) {
      if (log_cb) log_cb(line.c_str(), user_data);
    };
    const auto on_progress = [&](double percent) {
      if (cb) cb(percent, user_data);
    };
    openrom::PluginExecutor executor(plugins_dir);
    const auto result = executor.run_action(
        manifest, action_id, fields, output_dir ? output_dir : "", on_log,
        on_progress);
    out->success = result.success ? 1 : 0;
    out->exit_code = result.exit_code;
    copy_buf(out->output_path, sizeof(out->output_path), result.output_path);
    copy_buf(out->error, sizeof(out->error), result.error);
    if (!result.success) openrom::set_error(result.error);
    return result.success ? 1 : 0;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    copy_buf(out->error, sizeof(out->error), e.what());
    return 0;
  }
}

int openrom_watch_folder_run(const char* input_dir, const char* output_dir,
                             const char* target_format,
                             const char* compression, int verify,
                             int delete_source, int settle_seconds, int simd) {
  openrom::clear_error();
  if (!input_dir || !output_dir) {
    openrom::set_error("input_dir and output_dir must not be null");
    return 0;
  }
  try {
    openrom::WatchFolderOptions options;
    options.input_dir = input_dir;
    options.output_dir = output_dir;
    if (target_format && *target_format) options.target_format = target_format;
    if (compression && *compression) options.compression = compression;
    options.verify = verify != 0;
    options.delete_source = delete_source != 0;
    options.simd = simd != 0;
    if (settle_seconds > 0) options.settle_seconds = settle_seconds;
    openrom::WatchFolderDaemon daemon(options);
    daemon.start();
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_watch_folder_start(const char* input_dir, const char* output_dir,
                               const char* target_format,
                               const char* compression, int verify,
                               int delete_source, int settle_seconds, int simd,
                               OpenRomLogCallback log_cb, void* user_data,
                               OpenRomWatchHandle* out_handle) {
  openrom::clear_error();
  if (!input_dir || !output_dir || !out_handle) {
    openrom::set_error("input_dir, output_dir and out_handle are required");
    return 0;
  }
  *out_handle = 0;
  try {
    openrom::WatchFolderOptions options;
    options.input_dir = input_dir;
    options.output_dir = output_dir;
    if (target_format && *target_format) options.target_format = target_format;
    if (compression && *compression) options.compression = compression;
    options.verify = verify != 0;
    options.delete_source = delete_source != 0;
    options.simd = simd != 0;
    if (settle_seconds > 0) options.settle_seconds = settle_seconds;

    auto task = std::make_shared<WatchTask>();
    task->log_callback = log_cb;
    task->user_data = user_data;
    task->daemon = std::make_unique<openrom::WatchFolderDaemon>(options);
    task->daemon->set_callbacks([task](const std::string& line) {
      if (task->log_callback) task->log_callback(line.c_str(), task->user_data);
    });
    const OpenRomWatchHandle handle =
        watch_registry().next_handle.fetch_add(1);
    task->running.store(true);
    {
      std::lock_guard<std::mutex> lock(watch_registry().mutex);
      watch_registry().tasks.emplace(handle, task);
    }
    try {
      task->thread = std::thread([task] {
        try {
          task->daemon->start();
        } catch (const std::exception& e) {
          task->error = e.what();
        } catch (...) {
          task->error = "Unknown watch-folder error";
        }
        task->running.store(false);
      });
    } catch (...) {
      std::lock_guard<std::mutex> lock(watch_registry().mutex);
      watch_registry().tasks.erase(handle);
      throw;
    }
    *out_handle = handle;
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_watch_folder_stop(OpenRomWatchHandle handle) {
  std::shared_ptr<WatchTask> task;
  {
    std::lock_guard<std::mutex> lock(watch_registry().mutex);
    const auto found = watch_registry().tasks.find(handle);
    if (found == watch_registry().tasks.end()) return 0;
    task = found->second;
    task->daemon->stop();
    if (task->running.load()) return 1;
    watch_registry().tasks.erase(found);
  }
  if (task->thread.joinable()) task->thread.join();
  if (!task->error.empty()) openrom::set_error(task->error);
  return 1;
}

int openrom_watch_folder_is_running(OpenRomWatchHandle handle) {
  std::lock_guard<std::mutex> lock(watch_registry().mutex);
  const auto found = watch_registry().tasks.find(handle);
  return found != watch_registry().tasks.end() && found->second->running.load()
             ? 1
             : 0;
}

}  // extern "C"
