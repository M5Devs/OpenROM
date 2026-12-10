#include "openrom.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "common.h"
#include "detector.h"
#include "hash.h"
#include "modules.h"
#include "compressor.h"
#include "converter.h"
#include "dcp.h"
#include "patcher.h"
#include "patch_builder.h"
#include "tools.h"
#include "mame_auditor.h"
#include "renamer.h"
#include "plugin.h"
#include "watch_folder.h"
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

std::vector<std::string> split(const std::string& value, char separator) {
  std::vector<std::string> parts;
  std::string current;
  for (char c : value) {
    if (c == separator) {
      parts.push_back(openrom::trim(current));
      current.clear();
    } else {
      current.push_back(c);
    }
  }
  if (!current.empty()) parts.push_back(openrom::trim(current));
  return parts;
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

int openrom_read_ipbin(const char* path, OpenRomIpbinInfo* out) {
  openrom::clear_error();
  if (!path || !out) {
    openrom::set_error("path and out must not be null");
    return 0;
  }
  try {
    const auto info = openrom::read_ipbin(path);
    std::memset(out, 0, sizeof(*out));
    copy_buf(out->hardware_id, sizeof(out->hardware_id), info.hardware_id);
    copy_buf(out->maker_id, sizeof(out->maker_id), info.maker_id);
    copy_buf(out->product_number, sizeof(out->product_number), info.product_number);
    copy_buf(out->product_version, sizeof(out->product_version), info.product_version);
    copy_buf(out->release_date, sizeof(out->release_date), info.release_date);
    copy_buf(out->boot_filename, sizeof(out->boot_filename), info.boot_filename);
    copy_buf(out->software_type, sizeof(out->software_type), info.software_type);
    copy_buf(out->region_code, sizeof(out->region_code), info.region_code);
    copy_buf(out->peripherals, sizeof(out->peripherals), info.peripherals);
    copy_buf(out->product_name, sizeof(out->product_name), info.product_name);
    copy_buf(out->product_name_2, sizeof(out->product_name_2), info.product_name_2);
    copy_buf(out->regions, sizeof(out->regions), join(info.regions, ","));
    std::memcpy(out->raw, info.raw.data(), 2048);
    out->has_raw = 1;
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_write_ipbin(const OpenRomIpbinInfo* info, const char* output_path) {
  openrom::clear_error();
  if (!info || !output_path) {
    openrom::set_error("info and output_path must not be null");
    return 0;
  }
  try {
    openrom::IpbinInfo target;
    target.hardware_id = info->hardware_id;
    target.maker_id = info->maker_id;
    target.product_number = info->product_number;
    target.product_version = info->product_version;
    target.release_date = info->release_date;
    target.boot_filename = info->boot_filename;
    target.software_type = info->software_type;
    target.region_code = info->region_code;
    target.peripherals = info->peripherals;
    target.product_name = info->product_name;
    target.product_name_2 = info->product_name_2;
    target.regions = split(info->regions, ',');
    if (info->has_raw) {
      target.raw.assign(info->raw, info->raw + 2048);
    }
    openrom::write_ipbin(target, output_path);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_set_region_free(OpenRomIpbinInfo* info) {
  openrom::clear_error();
  if (!info) {
    openrom::set_error("info must not be null");
    return 0;
  }
  copy_buf(info->regions, sizeof(info->regions), "Japan,USA,Europe");
  return 1;
}

int openrom_set_vga_enabled(OpenRomIpbinInfo* info) {
  openrom::clear_error();
  if (!info) {
    openrom::set_error("info must not be null");
    return 0;
  }
  try {
    openrom::IpbinInfo target;
    target.peripherals = info->peripherals;
    openrom::set_vga_enabled(target);
    copy_buf(info->peripherals, sizeof(info->peripherals), target.peripherals);
    return 1;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return 0;
  }
}

int openrom_parse_gdi(const char* gdi_path, OpenRomGdiTrack* tracks, int max_tracks) {
  openrom::clear_error();
  if (!gdi_path || !tracks || max_tracks <= 0) {
    openrom::set_error("gdi_path, tracks and max_tracks must be valid");
    return -1;
  }
  try {
    const auto parsed = openrom::parse_gdi(gdi_path);
    const int count = static_cast<int>(
        std::min<size_t>(parsed.size(), static_cast<size_t>(max_tracks)));
    for (int i = 0; i < count; ++i) {
      const auto& source = parsed[static_cast<size_t>(i)];
      auto& target = tracks[i];
      std::memset(&target, 0, sizeof(target));
      target.number = source.number;
      target.lba = source.lba;
      target.track_type = source.track_type;
      target.sector_size = source.sector_size;
      copy_buf(target.filename, sizeof(target.filename), source.filename);
      target.filesize = source.filesize;
    }
    return count;
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return -1;
  }
}

char* openrom_parse_gdi_json(const char* gdi_path) {
  openrom::clear_error();
  if (!gdi_path) {
    openrom::set_error("gdi_path must not be null");
    return dup_string("[]");
  }
  try {
    return dup_string(openrom::gdi_json(gdi_path));
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return dup_string(std::string("{\"error\":\"") + openrom::json_escape(e.what()) + "\"}");
  }
}

int openrom_extract_ipbin_from_gdi(const char* gdi_path, unsigned char* out,
                                   size_t out_len) {
  openrom::clear_error();
  if (!gdi_path || !out) {
    openrom::set_error("gdi_path and out must not be null");
    return -1;
  }
  try {
    const auto data = openrom::extract_ipbin_from_gdi(gdi_path);
    if (out_len < data.size()) {
      openrom::set_error("Output buffer too small");
      return -1;
    }
    std::memcpy(out, data.data(), data.size());
    return static_cast<int>(data.size());
  } catch (const std::exception& e) {
    openrom::set_error(e.what());
    return -1;
  }
}


int openrom_convert(const char* input, const char* output_dir,
                    const OpenRomConversionOptions* options,
                    OpenRomConversionResult* out, OpenRomProgressCallback cb,
                    void* user_data) {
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
      job.simd = options->simd != 0;
    }
    openrom::Converter converter(
        nullptr, nullptr,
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

int openrom_is_supported_patch(const char* patch_path) {
  if (!patch_path) return 0;
  return openrom::is_supported_patch(patch_path) ? 1 : 0;
}

int openrom_dcp_build(const char* original_dir, const char* modified_dir,
                      const char* output_path, int use_xdelta,
                      OpenRomDcpResult* out) {
  openrom::clear_error();
  if (!original_dir || !modified_dir || !output_path || !out) {
    openrom::set_error("original_dir, modified_dir, output_path and out must not be null");
    return 0;
  }
  try {
    const openrom::DcpResult result = openrom::dcp_build(
        original_dir, modified_dir, output_path, use_xdelta != 0);
    std::memset(out, 0, sizeof(*out));
    out->success = result.success ? 1 : 0;
    out->files_patched = result.files_patched;
    out->xdelta_applied = result.xdelta_applied;
    out->ipbin_replaced = result.ipbin_replaced ? 1 : 0;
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

int openrom_dcp_apply(const char* dcp_path, const char* disc_dir,
                      const char* output_dir, int ignore_checksum,
                      OpenRomDcpResult* out) {
  openrom::clear_error();
  if (!dcp_path || !disc_dir || !output_dir || !out) {
    openrom::set_error("dcp_path, disc_dir, output_dir and out must not be null");
    return 0;
  }
  try {
    const openrom::DcpResult result = openrom::dcp_apply(
        dcp_path, disc_dir, output_dir, ignore_checksum != 0);
    std::memset(out, 0, sizeof(*out));
    out->success = result.success ? 1 : 0;
    out->files_patched = result.files_patched;
    out->xdelta_applied = result.xdelta_applied;
    out->ipbin_replaced = result.ipbin_replaced ? 1 : 0;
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


}  // extern "C"
