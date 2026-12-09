#include "openrom.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

#include "common.h"
#include "detector.h"
#include "hash.h"
#include "modules.h"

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

}  // extern "C"
