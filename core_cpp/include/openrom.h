#ifndef OPENROM_CORE_H
#define OPENROM_CORE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
#  if defined(OPENROM_CORE_BUILD)
#    define OPENROM_CORE_API __declspec(dllexport)
#  else
#    define OPENROM_CORE_API __declspec(dllimport)
#  endif
#else
#  define OPENROM_CORE_API __attribute__((visibility("default")))
#endif

#define OPENROM_CORE_VERSION "4.1.1"
#define OPENROM_PATH_MAX 1024

typedef void (*OpenRomProgressCallback)(double percent, void* user_data);

typedef struct OpenRomFileInfo {
  char format[32];
  char platform[64];
  int64_t size_bytes;
  char size_str[32];
  int needs_ecm_decode;
  char paired_cue[OPENROM_PATH_MAX];
  char paired_bin[OPENROM_PATH_MAX];
  char chd_type[8];
  char valid_targets[512];
  char badge_color[16];
} OpenRomFileInfo;

typedef struct OpenRomHashResult {
  char crc32[9];
  char md5[33];
  char sha1[41];
  char sha256[65];
  int64_t size;
  char size_human[32];
} OpenRomHashResult;

typedef struct OpenRomBinMergeResult {
  char merged_bin_path[OPENROM_PATH_MAX];
  char merged_cue_path[OPENROM_PATH_MAX];
} OpenRomBinMergeResult;

typedef struct OpenRomHeaderInfo {
  char system[16];
  int header_size;
  int has_header;
  char confidence[16];
} OpenRomHeaderInfo;

typedef struct OpenRomIpbinInfo {
  char hardware_id[17];
  char maker_id[17];
  char product_number[11];
  char product_version[7];
  char release_date[9];
  char boot_filename[9];
  char software_type[17];
  char region_code[9];
  char peripherals[9];
  char product_name[17];
  char product_name_2[17];
  char regions[64];
  unsigned char raw[2048];
  int has_raw;
} OpenRomIpbinInfo;

typedef struct OpenRomGdiTrack {
  int number;
  int lba;
  int track_type;
  int sector_size;
  char filename[OPENROM_PATH_MAX];
  int64_t filesize;
} OpenRomGdiTrack;

OPENROM_CORE_API const char* openrom_version(void);
OPENROM_CORE_API void openrom_free_string(char* value);
OPENROM_CORE_API const char* openrom_last_error(void);
OPENROM_CORE_API char* openrom_last_error_copy(void);
OPENROM_CORE_API void openrom_clear_error(void);

OPENROM_CORE_API int openrom_detect_file(const char* path, OpenRomFileInfo* out);
OPENROM_CORE_API char* openrom_detect_file_json(const char* path);
OPENROM_CORE_API char* openrom_detect_folder_json(const char* folder);
OPENROM_CORE_API char* openrom_extension(const char* filename);
OPENROM_CORE_API char* openrom_output_name(const char* input, const char* ext);
OPENROM_CORE_API char* openrom_valid_targets(const char* fmt);
OPENROM_CORE_API char* openrom_command_preview(const char* fmt, const char* target, const char* filename);
OPENROM_CORE_API const char* openrom_badge_color(const char* fmt);
OPENROM_CORE_API char* openrom_human_bytes(int64_t size);

OPENROM_CORE_API int openrom_hash_file(const char* path, OpenRomHashResult* out);
OPENROM_CORE_API int openrom_hash_file_ex(const char* path, OpenRomHashResult* out,
                                           OpenRomProgressCallback cb, void* user_data);
OPENROM_CORE_API char* openrom_hash_file_json(const char* path);

OPENROM_CORE_API int openrom_merge_bins(const char* cue_path, const char* output_dir,
                                         OpenRomBinMergeResult* out);
OPENROM_CORE_API int openrom_merge_bins_ex(const char* cue_path, const char* output_dir,
                                           OpenRomBinMergeResult* out,
                                           OpenRomProgressCallback cb, void* user_data);

OPENROM_CORE_API char* openrom_detect_bin_mode(const char* bin_path);
OPENROM_CORE_API int openrom_generate_cue(const char* bin_path, const char* output_dir,
                                          char* out_path, size_t out_len);

OPENROM_CORE_API int openrom_detect_header(const char* path, OpenRomHeaderInfo* out);
OPENROM_CORE_API int openrom_remove_header(const char* path, const char* output_dir,
                                           int backup, char* out_path, size_t out_len);

OPENROM_CORE_API int openrom_read_ipbin(const char* path, OpenRomIpbinInfo* out);
OPENROM_CORE_API int openrom_write_ipbin(const OpenRomIpbinInfo* info, const char* output_path);
OPENROM_CORE_API int openrom_set_region_free(OpenRomIpbinInfo* info);
OPENROM_CORE_API int openrom_set_vga_enabled(OpenRomIpbinInfo* info);

OPENROM_CORE_API int openrom_parse_gdi(const char* gdi_path, OpenRomGdiTrack* tracks, int max_tracks);
OPENROM_CORE_API char* openrom_parse_gdi_json(const char* gdi_path);
OPENROM_CORE_API int openrom_extract_ipbin_from_gdi(const char* gdi_path,
                                                    unsigned char* out, size_t out_len);

#ifdef __cplusplus
}
#endif

#endif
