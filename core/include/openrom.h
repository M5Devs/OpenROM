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

#define OPENROM_CORE_VERSION "5.2.1"
#define OPENROM_PATH_MAX 1024

typedef void (*OpenRomProgressCallback)(double percent, void* user_data);
typedef void (*OpenRomLogCallback)(const char* line, void* user_data);
typedef uint64_t OpenRomWatchHandle;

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

typedef OpenRomProgressCallback openrom_progress_cb;

typedef struct OpenRomConversionOptions {
  const char* target_format;
  const char* compression;
  int verify;
  int verify_after;
  int delete_source;
  int simd;
  const char* force_platform;
  const char* media;
  const char* audio_codec;
} OpenRomConversionOptions;

typedef struct OpenRomPresetPlan {
  int known;
  char target_format[16];
  char compression[32];
  char media[8];
  char frontend[32];
  int auto_m3u;
  int copy_original;
  char explanation[512];
} OpenRomPresetPlan;

typedef struct OpenRomSyncOptions {
  const char* source_folder;
  const char* target_folder;
  const char* frontend;  // NULL/"" = flat target
  const char* preset;    // NULL/"" = auto per-console
  int prefer_retroachievements;
  int verify_after;
  int delete_source;
  int dry_run;
  const char* const* preferred_paths;
  int preferred_path_count;
} OpenRomSyncOptions;

typedef struct OpenRomConversionResult {
  int success;
  int64_t original_size;
  int64_t output_size;
  char error[512];
} OpenRomConversionResult;

typedef struct OpenRomPatchResult {
  int success;
  char format[32];
  char error[512];
} OpenRomPatchResult;

typedef struct OpenRomPatchBuildResult {
  int success;
  char format[32];
  char output_path[OPENROM_PATH_MAX];
  char manifest_path[OPENROM_PATH_MAX];
  int64_t output_size;
  char error[512];
} OpenRomPatchBuildResult;

typedef struct OpenRomPluginActionResult {
  int success;
  int exit_code;
  char output_path[OPENROM_PATH_MAX];
  char error[512];
} OpenRomPluginActionResult;

typedef struct OpenRomCompressionResult {
  int success;
  char error[512];
} OpenRomCompressionResult;

OPENROM_CORE_API const char* openrom_version(void);
OPENROM_CORE_API void openrom_free_string(char* value);
OPENROM_CORE_API const char* openrom_last_error(void);

/// Strict opt-in crash reporting. Both flags are persisted in config.json and
/// default to off. Returns 1 when set/enabled, 0 otherwise.
OPENROM_CORE_API int openrom_crash_reporting_enabled(void);
OPENROM_CORE_API void openrom_set_crash_reporting_enabled(int enabled);
OPENROM_CORE_API int openrom_crash_reporting_asked(void);
OPENROM_CORE_API void openrom_set_crash_reporting_asked(int asked);
/// 1 when this build has a non-empty compiled-in DSN.
OPENROM_CORE_API int openrom_crash_reporting_configured(void);
/// Initializes Sentry only when reporting is enabled and a DSN is present.
OPENROM_CORE_API int openrom_init_crash_reporting(void);
OPENROM_CORE_API void openrom_shutdown_crash_reporting(void);

/// Returned by `openrom_semver_compare` when a version string is not parseable.
#define OPENROM_SEMVER_INVALID (-2147483647 - 1)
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
OPENROM_CORE_API int openrom_generate_m3u(const char* const* disc_paths,
                                          int disc_count,
                                          const char* output_dir,
                                          int relative_paths,
                                          char* out_path,
                                          size_t out_len);
OPENROM_CORE_API int openrom_transform_rom_file(const char* path,
                                                 const char* output_dir,
                                                 const char* operation,
                                                 char* out_path,
                                                 size_t out_len);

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

/// Prepends a copier/emulator header (smc/ines/fds/lnx) to a ROM.
OPENROM_CORE_API int openrom_add_header(const char* path, const char* output_dir,
                                        const char* header_type, int backup,
                                        char* out_path, size_t out_len);

typedef struct OpenRomChecksumResult {
  int fixed;
  int changed;
  char system[16];
  char error[512];
} OpenRomChecksumResult;

/// Rewrites the internal checksum of a ROM (auto-detected or `system`-forced).
OPENROM_CORE_API int openrom_fix_checksum(const char* path, const char* output_dir,
                                          const char* system, int backup,
                                          OpenRomChecksumResult* out);

typedef struct OpenRomPatchChainOptions {
  int ignore_checksum;
  int overwrite;
  int fix_checksum;
  const char* header_mode;      // NULL or "" for none; "auto"/"strip"/"add:smc"...
  const char* checksum_system;  // NULL or "" for auto-detection
} OpenRomPatchChainOptions;

typedef struct OpenRomPatchChainResult {
  int success;
  char format[32];
  char output_path[OPENROM_PATH_MAX];
  char error[512];
} OpenRomPatchChainResult;

/// Applies multiple patches sequentially onto one ROM, writing a single output.
OPENROM_CORE_API int openrom_patch_chain(const char* rom_path,
                                         const char* const* patch_paths,
                                         int patch_count, const char* output_path,
                                         const OpenRomPatchChainOptions* options,
                                         OpenRomPatchChainResult* out);

typedef struct OpenRomNdsTrimResult {
  char output_path[OPENROM_PATH_MAX];
  int64_t original_size;
  int64_t trimmed_size;
  int was_trimmed;
  char error[512];
} OpenRomNdsTrimResult;

OPENROM_CORE_API int openrom_trim_nds(const char* path, const char* output_dir,
                                      int untrim, OpenRomNdsTrimResult* out);

typedef struct OpenRomOrganizeResult {
  char frontend[64];
  char source_folder[OPENROM_PATH_MAX];
  char output_root[OPENROM_PATH_MAX];
  int dry_run;
  int organized;
  int skipped;
  char error[512];
} OpenRomOrganizeResult;

/// Emulator/handheld conversion presets (JSON array). Free with
/// openrom_free_string.
OPENROM_CORE_API char* openrom_presets_json(void);
/// Resolve a preset for a detected platform/format (JSON object).
OPENROM_CORE_API char* openrom_preset_plan_json(const char* preset,
                                                const char* platform,
                                                const char* input_format,
                                                int disc_count);
/// Plan or run a convert-on-copy sync to an SD card / handheld. Returns a
/// malloc'd JSON object with totals, storage estimate and per-file actions.
OPENROM_CORE_API char* openrom_sync_handheld_json(
    const OpenRomSyncOptions* options);
OPENROM_CORE_API int openrom_resolve_preset(const char* preset,
                                             const char* platform,
                                             const char* input_format,
                                             int disc_count,
                                             OpenRomPresetPlan* out);

OPENROM_CORE_API char* openrom_organize_list_presets_json(void);
OPENROM_CORE_API int openrom_organize_folder(const char* frontend,
                                             const char* source_folder,
                                             const char* output_root,
                                             int dry_run,
                                             OpenRomOrganizeResult* out);

OPENROM_CORE_API int openrom_convert(const char* input, const char* output_dir,
                                     const OpenRomConversionOptions* options,
                                     OpenRomConversionResult* out,
                                     OpenRomProgressCallback cb, void* user_data);
/// Same as openrom_convert, plus live tool output through `log_cb`. The
/// callback receives one line at a time and may run on the calling thread.
OPENROM_CORE_API int openrom_convert_with_log(
    const char* input, const char* output_dir,
    const OpenRomConversionOptions* options, OpenRomConversionResult* out,
    OpenRomProgressCallback cb, OpenRomLogCallback log_cb, void* user_data);
OPENROM_CORE_API int openrom_patch(const char* patch_path, const char* rom_path,
                                   const char* output_path, int ignore_checksum,
                                   OpenRomPatchResult* out);
OPENROM_CORE_API int openrom_build_patch(
    const char* original_path, const char* modified_path, const char* output_path,
    const char* format, const char* description, int image_type,
    OpenRomPatchBuildResult* out, OpenRomProgressCallback cb, void* user_data);
// Builds one patch per modified ROM into `output_dir`. Returns a malloc'd JSON
// object: {"built":N,"failed":M,"items":[{"modified_path":...,"success":...,
// "format":...,"output_path":...,"output_size":...,"error":...}]}. Free with
// openrom_free_string. Returns NULL on a fatal error (see openrom_last_error).
OPENROM_CORE_API char* openrom_build_patch_batch(
    const char* original_path, const char* const* modified_paths, int count,
    const char* output_dir, const char* format, const char* description,
    int image_type, OpenRomProgressCallback cb, void* user_data);
OPENROM_CORE_API char* openrom_patch_format(const char* patch_path);
OPENROM_CORE_API int openrom_is_supported_patch(const char* patch_path);
OPENROM_CORE_API int openrom_compress(const char* input, const char* output_dir,
                                      const char* format, const char* level,
                                      int delete_source,
                                      OpenRomCompressionResult* out,
                                      OpenRomProgressCallback cb, void* user_data);
OPENROM_CORE_API int openrom_extract_archive(const char* archive,
                                             const char* output_dir,
                                             int delete_source,
                                             OpenRomCompressionResult* out,
                                             OpenRomProgressCallback cb,
                                             void* user_data);
OPENROM_CORE_API char* openrom_tool_path(const char* tool);
OPENROM_CORE_API int openrom_tool_simd_available(void);

/* Phase 3: auditing, renaming, plugins and watch folders. */
OPENROM_CORE_API char* openrom_mame_dat_json(const char* dat_path);
OPENROM_CORE_API char* openrom_mame_audit_json(const char* dat_path,
                                                const char* folder,
                                                int verify_crc,
                                                int report_missing_sets,
                                                int only_present_sets,
                                                int include_bios_sets);
OPENROM_CORE_API char* openrom_dat_header_json(const char* dat_path);
OPENROM_CORE_API char* openrom_rom_scan_json(const char* folder,
                                             const char* const* dat_paths,
                                             int dat_count);
OPENROM_CORE_API char* openrom_rename_roms_json(const char* scan_json,
                                                 int dry_run);
OPENROM_CORE_API char* openrom_1g1r_json(const char* folder,
                                         const char* region_priority_csv,
                                         int dry_run, int move_duplicates);
OPENROM_CORE_API char* openrom_plugin_init_json(const char* target_dir,
                                                const char* name,
                                                const char* id,
                                                const char* category,
                                                const char* core_version);
OPENROM_CORE_API char* openrom_plugin_validate_json(const char* path,
                                                    const char* core_version);
OPENROM_CORE_API char* openrom_plugin_pack_json(const char* source_dir,
                                                const char* output_path,
                                                const char* core_version);
OPENROM_CORE_API char* openrom_plugin_list_json(const char* plugins_dir,
                                                const char* core_version);
OPENROM_CORE_API char* openrom_plugin_install_json(
    const char* archive_path, const char* plugins_dir,
    const char* expected_sha256, const char* expected_id,
    const char* expected_version, const char* core_version);
OPENROM_CORE_API char* openrom_plugin_uninstall_json(const char* plugins_dir,
                                                     const char* plugin_id);
OPENROM_CORE_API char* openrom_plugin_run_json(
    const char* plugins_dir, const char* plugin_id, const char* from,
    const char* to, const char* input_path, const char* output_dir,
    const char* cue_path);
OPENROM_CORE_API char* openrom_plugin_inspect_json(
    const char* plugins_dir, const char* plugin_id);
/// SemVer 2.0.0 precedence of two version strings (loosely parsed).
/// Returns -1, 0 or 1; `OPENROM_SEMVER_INVALID` when either side does not parse.
OPENROM_CORE_API int openrom_semver_compare(const char* a, const char* b);
/// 1 when `core_version` satisfies `min_core_version` (empty minimum = always),
/// 0 otherwise. Same rule `openrom_plugin_list_json` applies when filtering.
OPENROM_CORE_API int openrom_plugin_is_compatible(const char* core_version,
                                                  const char* min_core_version);
OPENROM_CORE_API int openrom_run_plugin_action(
    const char* plugins_dir, const char* plugin_id, const char* action_id,
    const char* fields_json, const char* output_dir,
    OpenRomPluginActionResult* out, OpenRomProgressCallback cb,
    OpenRomLogCallback log_cb, void* user_data);
OPENROM_CORE_API int openrom_watch_folder_run(
    const char* input_dir, const char* output_dir, const char* target_format,
    const char* compression, int verify, int delete_source, int settle_seconds,
    int simd);
OPENROM_CORE_API int openrom_watch_folder_start(
    const char* input_dir, const char* output_dir, const char* target_format,
    const char* compression, int verify, int delete_source,
    int settle_seconds, int simd, OpenRomLogCallback log_cb,
    void* user_data, OpenRomWatchHandle* out_handle);
OPENROM_CORE_API int openrom_watch_folder_stop(OpenRomWatchHandle handle);
OPENROM_CORE_API int openrom_watch_folder_is_running(OpenRomWatchHandle handle);

#ifdef __cplusplus
}
#endif

#endif
