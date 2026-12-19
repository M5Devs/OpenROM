#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "openrom.h"
#include "config.h"
#include "patcher.h"

namespace {

void print_help() {
  std::cout
      << "openrom-cli " << openrom_version() << "\n\n"
      << "Usage: openrom-cli <command> [options]\n\n"
      << "Commands:\n"
      << "  --detect <file>                 Detect format/platform (JSON)\n"
      << "  --detect-folder <dir>           Detect supported files in a folder (JSON)\n"
      << "  --hash <file> [--json]          CRC32/MD5/SHA-1/SHA-256\n"
      << "  --merge-bins <cue> [--output <dir>]\n"
      << "  --generate-cue <bin> [--output <dir>]\n"
      << "  --detect-header <file>          NES/SNES/GB header detection\n"
      << "  --remove-header <file> [--output <dir>] [--no-backup]\n"
      << "  --add-header <file> --type <smc|ines|fds|lnx> [--output <dir>] [--no-backup]\n"
      << "  --fix-checksum <file> [--output <dir>] [--system <snes|gb|md|n64|gba|sms|gg>]\n"
      << "                                  [--no-backup]\n"
      << "  --patch-chain <rom> <out> <patch1> [patch2 ...]\n"
      << "                                  [--ignore-checksum] [--overwrite] [--fix-checksum]\n"
      << "                                  [--header auto|strip|add:smc|add:ines]\n"
      << "                                  [--checksum-system <s>]\n"
      << "  --trim-nds <file> [--output <dir>] [--untrim]\n"
      << "                  Trim or restore Nintendo DS (.nds) padding from header ROM size\n"
      << "  --organize <frontend> <folder> --output <dir> [--dry-run]\n"
      << "                  Organize ROMs into a frontend preset folder structure\n"
      << "  --organize-list  List supported frontend presets\n"
      << "  --list-presets   List emulator/handheld conversion presets (JSON)\n"
      << "  --convert <file> [--target <fmt>] [--preset <id>] [--output <dir>]\n"
      << "                                  [--compression <level>]\n"
      << "                                  [--verify] [--verify-after] [--delete-source]\n"
      << "                                  [--simd] [--platform <p>]\n"
      << "                                  [--media cd|dvd] [--audio-codec <c>]\n"
      << "  --sync-handheld <source> <target> [--frontend <id>] [--preset <id>]\n"
      << "                                  [--preferred <file>]... [--dry-run]\n"
      << "                                  [--verify-after] [--delete-source]\n"
      << "  --patch <patch> <rom> <out> [--ignore-checksum]\n"
      << "                                  [--output-naming patch|patched|suffix]\n"
      << "                  <rom>/<patch> may be .zip or .7z (patched in place inside)\n"
      << "  --build-patch <orig> <mod> <out> --format <ips|ips32|bps|ups|ppf|ebp|aps-gba|aps-n64|xdelta>\n"
      << "                                  [--description <text>] [--image-type cd|dvd]\n"
      << "  --build-patch-batch <orig> <outdir> <mod1> [mod2 ...] --format <fmt>\n"
      << "                                  [--description <text>] [--image-type cd|dvd]\n"
      << "  --patch-format <patch>          Detect a patch format\n"
      << "  --compress <file> --output <dir> [--format zip|7z] [--level fast|normal|ultra]\n"
      << "  --extract <archive> --output <dir> [--delete-source]\n"
      << "  --mame-audit <dat> <folder> [--include-bios] [--only-present]\n"
      << "                                  [--no-crc] [--no-missing-sets]\n"
      << "  --mame-dat <dat>                Parse a MAME/Logiqx DAT (JSON)\n"
      << "  --dat-header <dat>              Read a DAT header (JSON)\n"
      << "  --scan-roms <folder> [--dat <dat>]... [--rename] [--dry-run]\n"
      << "  --1g1r <folder> [--priority USA,Europe,Japan] [--apply] [--json]\n"
      << "  --plugin-init <dir> [--id <id>] [--name <name>] [--category <c>]\n"
      << "  --plugin-validate <path>        Validate a plugin folder or .orplug\n"
      << "  --plugin-pack <dir> [--output <file>]\n"
      << "  --plugin-install <archive> [--plugins-dir <dir>] [--sha256 <hex>]\n"
      << "  --plugin-list [--plugins-dir <dir>]\n"
      << "  --plugin-uninstall <id> [--plugins-dir <dir>]\n"
      << "  --plugin-run <id> <from> <to> <input> --output <dir> [--cue <cue>]\n"
      << "  --watch <input> <output> [--format CHD] [--compression Normal]\n"
      << "                                  [--verify] [--delete-source] [--settle 3]\n"
      << "  --tool <name>                   Resolve a bundled/external tool path\n"
      << "  --simd-available                Report chdman-simd availability\n"
      << "  --extension <name>              Resolve a known extension\n"
      << "  --output-name <input> <ext>     Build an output filename\n"
      << "  --valid-targets <fmt>           List conversion targets\n"
      << "  --command-preview <fmt> <target> [filename]\n"
      << "  --human-bytes <n>               Format a byte count\n"
      << "  --version                       Print version\n"
      << "  --help                          Show this help\n";
}

bool has_flag(const std::vector<std::string>& args, const std::string& flag) {
  for (const auto& arg : args) {
    if (arg == flag) return true;
  }
  return false;
}

std::string option_value(const std::vector<std::string>& args,
                         const std::string& option) {
  for (size_t i = 0; i + 1 < args.size(); ++i) {
    if (args[i] == option) return args[i + 1];
  }
  return {};
}

std::vector<std::string> option_values(const std::vector<std::string>& args,
                                       const std::string& option) {
  std::vector<std::string> values;
  for (size_t i = 0; i + 1 < args.size(); ++i) {
    if (args[i] == option) values.push_back(args[i + 1]);
  }
  return values;
}

bool simd_enabled(const std::vector<std::string>& args) {
  if (has_flag(args, "--no-simd")) return false;
  if (has_flag(args, "--simd")) return true;
  const auto config = openrom::load_config();
  const auto it = config.find("simd");
  if (it == config.end()) return false;
  return it->second == "true" || it->second == "1" || it->second == "yes" ||
         it->second == "on";
}

int emit_json(char* value) {
  const std::string text = value ? value : "";
  openrom_free_string(value);
  if (text.rfind("{\"error\":", 0) == 0 &&
      text.rfind("{\"error\":\"\"", 0) != 0) {
    std::cerr << text << "\n";
    return 1;
  }
  std::cout << text << "\n";
  return 0;
}

int fail(const std::string& message) {
  const char* last = openrom_last_error();
  if (last && *last) {
    std::cerr << message << ": " << last << "\n";
  } else {
    std::cerr << message << "\n";
  }
  return 1;
}

}  // namespace

int main(int argc, char** argv) {
  std::vector<std::string> args(argv + 1, argv + argc);
  if (args.empty() || args[0] == "--help" || args[0] == "-h") {
    print_help();
    return 0;
  }
  if (args[0] == "--version") {
    std::cout << "openrom " << openrom_version() << "\n";
    return 0;
  }

  const std::string command = args[0];

  if (command == "--detect" && args.size() >= 2) {
    char* json = openrom_detect_file_json(args[1].c_str());
    const std::string text = json ? json : "";
    openrom_free_string(json);
    if (text.rfind("{\"error\":", 0) == 0 &&
      text.rfind("{\"error\":\"\"", 0) != 0) {
      std::cerr << text << "\n";
      return 1;
    }
    std::cout << text << "\n";
    return 0;
  }

  if (command == "--detect-folder" && args.size() >= 2) {
    char* json = openrom_detect_folder_json(args[1].c_str());
    const std::string text = json ? json : "";
    openrom_free_string(json);
    std::cout << text << "\n";
    return 0;
  }

  if (command == "--hash" && args.size() >= 2) {
    if (has_flag(args, "--json")) {
      char* json = openrom_hash_file_json(args[1].c_str());
      const std::string text = json ? json : "";
      openrom_free_string(json);
      if (text.rfind("{\"error\":", 0) == 0 &&
      text.rfind("{\"error\":\"\"", 0) != 0) {
        std::cerr << text << "\n";
        return 1;
      }
      std::cout << text << "\n";
      return 0;
    }
    OpenRomHashResult result{};
    if (!openrom_hash_file(args[1].c_str(), &result)) {
      return fail("hash failed");
    }
    std::cout << "CRC32:  " << result.crc32 << "\n"
              << "MD5:    " << result.md5 << "\n"
              << "SHA1:   " << result.sha1 << "\n"
              << "SHA256: " << result.sha256 << "\n"
              << "Size:   " << result.size << " (" << result.size_human << ")\n";
    return 0;
  }

  if (command == "--merge-bins" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    OpenRomBinMergeResult result{};
    if (!openrom_merge_bins(args[1].c_str(),
                            output.empty() ? nullptr : output.c_str(), &result)) {
      return fail("merge failed");
    }
    std::cout << result.merged_bin_path << "\n" << result.merged_cue_path << "\n";
    return 0;
  }

  if (command == "--generate-cue" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    char path[OPENROM_PATH_MAX]{};
    if (!openrom_generate_cue(args[1].c_str(),
                              output.empty() ? nullptr : output.c_str(), path,
                              sizeof(path))) {
      return fail("cue generation failed");
    }
    std::cout << path << "\n";
    return 0;
  }

  if (command == "--detect-header" && args.size() >= 2) {
    OpenRomHeaderInfo info{};
    const int result = openrom_detect_header(args[1].c_str(), &info);
    if (result < 0) return fail("header detection failed");
    if (result == 0) {
      std::cout << "No header detected\n";
      return 0;
    }
    std::cout << "System: " << info.system << "\n"
              << "Header size: " << info.header_size << "\n"
              << "Has header: " << (info.has_header ? "true" : "false") << "\n"
              << "Confidence: " << info.confidence << "\n";
    return 0;
  }

  if (command == "--remove-header" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    char path[OPENROM_PATH_MAX]{};
    if (!openrom_remove_header(args[1].c_str(),
                               output.empty() ? nullptr : output.c_str(),
                               has_flag(args, "--no-backup") ? 0 : 1, path,
                               sizeof(path))) {
      return fail("header removal failed");
    }
    std::cout << path << "\n";
    return 0;
  }

  if (command == "--add-header" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    const std::string type = option_value(args, "--type");
    if (type.empty()) {
      std::cerr << "--add-header requires --type <smc|ines|fds|lnx>\n";
      return 1;
    }
    char path[OPENROM_PATH_MAX]{};
    if (!openrom_add_header(args[1].c_str(),
                            output.empty() ? nullptr : output.c_str(),
                            type.c_str(), has_flag(args, "--no-backup") ? 0 : 1,
                            path, sizeof(path))) {
      return fail("header addition failed");
    }
    std::cout << path << "\n";
    return 0;
  }

  if (command == "--fix-checksum" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    const std::string system = option_value(args, "--system");
    OpenRomChecksumResult result{};
    if (!openrom_fix_checksum(args[1].c_str(),
                              output.empty() ? nullptr : output.c_str(),
                              system.empty() ? nullptr : system.c_str(),
                              has_flag(args, "--no-backup") ? 0 : 1, &result)) {
      return fail("checksum fix failed");
    }
    std::cout << "System: " << result.system << "\n"
              << "Changed: " << (result.changed ? "true" : "false") << "\n";
    return 0;
  }

  if (command == "--patch-chain" && args.size() >= 4) {
    const std::string rom = args[1];
    std::string out = args[2];
    std::vector<std::string> patches;
    for (size_t i = 3; i < args.size(); ++i) {
      if (args[i].rfind("--", 0) == 0) continue;  // skip flags
      patches.push_back(args[i]);
    }
    if (patches.empty()) {
      std::cerr << "--patch-chain requires at least one patch file\n";
      return 1;
    }
    if (out == "auto" || out == "-") {
      std::string naming = option_value(args, "--output-naming");
      if (naming.empty()) naming = openrom::patch_output_naming();
      out = openrom::patch_output_path(rom, patches.back(), naming);
    }
    const std::string header = option_value(args, "--header");
    const std::string checksum_system = option_value(args, "--checksum-system");
    OpenRomPatchChainOptions options{};
    options.ignore_checksum = has_flag(args, "--ignore-checksum") ? 1 : 0;
    options.overwrite = has_flag(args, "--overwrite") ? 1 : 0;
    options.fix_checksum = has_flag(args, "--fix-checksum") ? 1 : 0;
    options.header_mode = header.empty() ? nullptr : header.c_str();
    options.checksum_system =
        checksum_system.empty() ? nullptr : checksum_system.c_str();
    std::vector<const char*> patch_ptrs;
    patch_ptrs.reserve(patches.size());
    for (const auto& p : patches) patch_ptrs.push_back(p.c_str());
    OpenRomPatchChainResult result{};
    if (!openrom_patch_chain(rom.c_str(), patch_ptrs.data(),
                             static_cast<int>(patch_ptrs.size()), out.c_str(),
                             &options, &result)) {
      return fail("patch chain failed");
    }
    std::cout << "Patched (" << result.format << "): " << result.output_path
              << "\n";
    return 0;
  }

  if (command == "--trim-nds" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    OpenRomNdsTrimResult result{};
    if (!openrom_trim_nds(args[1].c_str(),
                          output.empty() ? nullptr : output.c_str(),
                          has_flag(args, "--untrim") ? 1 : 0, &result)) {
      return fail("NDS trim failed");
    }
    std::cout << result.output_path << "\n"
              << "Original size: " << result.original_size << "\n"
              << "Trimmed size: " << result.trimmed_size << "\n"
              << "Was trimmed: " << (result.was_trimmed ? "true" : "false") << "\n";
    return 0;
  }

  if (command == "--list-presets") {
    char* presets = openrom_presets_json();
    std::cout << (presets ? presets : "") << "\n";
    openrom_free_string(presets);
    return 0;
  }

  if (command == "--sync-handheld" && args.size() >= 3) {
    const std::string frontend = option_value(args, "--frontend");
    const std::string preset = option_value(args, "--preset");
    const auto preferred = option_values(args, "--preferred");
    std::vector<const char*> preferred_ptrs;
    preferred_ptrs.reserve(preferred.size());
    for (const auto& path : preferred) preferred_ptrs.push_back(path.c_str());
    OpenRomSyncOptions options{};
    options.source_folder = args[1].c_str();
    options.target_folder = args[2].c_str();
    options.frontend = frontend.empty() ? nullptr : frontend.c_str();
    options.preset = preset.empty() ? nullptr : preset.c_str();
    options.prefer_retroachievements = has_flag(args, "--ra-preferred") ? 1 : 0;
    options.verify_after = has_flag(args, "--verify-after") ? 1 : 0;
    options.delete_source = has_flag(args, "--delete-source") ? 1 : 0;
    options.dry_run = has_flag(args, "--dry-run") ? 1 : 0;
    options.preferred_paths = preferred_ptrs.empty() ? nullptr : preferred_ptrs.data();
    options.preferred_path_count = static_cast<int>(preferred_ptrs.size());
    char* json = openrom_sync_handheld_json(&options);
    if (!json) return fail("sync failed");
    const int code = emit_json(json);
    return code;
  }

  if (command == "--organize-list") {
    char* presets = openrom_organize_list_presets_json();
    std::cout << (presets ? presets : "") << "\n";
    openrom_free_string(presets);
    return 0;
  }

  if (command == "--organize" && args.size() >= 3) {
    const std::string frontend = args[1];
    const std::string folder = args[2];
    const std::string output = option_value(args, "--output");
    if (output.empty()) {
      std::cerr << "--organize requires --output <dir>\n";
      return 1;
    }
    OpenRomOrganizeResult result{};
    if (!openrom_organize_folder(frontend.c_str(), folder.c_str(),
                                 output.c_str(), has_flag(args, "--dry-run") ? 1 : 0,
                                 &result)) {
      return fail("organize failed");
    }
    std::cout << "Frontend: " << result.frontend << "\n"
              << "Dry run: " << (result.dry_run ? "true" : "false") << "\n"
              << "Organized: " << result.organized << "\n"
              << "Skipped: " << result.skipped << "\n";
    return 0;
  }

  if (command == "--convert" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    std::string target = option_value(args, "--target");
    const std::string preset = option_value(args, "--preset");
    std::string compression = option_value(args, "--compression");
    std::string media = option_value(args, "--media");
    if (output.empty()) {
      std::cerr << "--convert requires --output\n";
      return 1;
    }
    if (!preset.empty()) {
      OpenRomFileInfo info{};
      if (!openrom_detect_file(args[1].c_str(), &info)) {
        return fail("preset detection failed");
      }
      OpenRomPresetPlan plan{};
      if (!openrom_resolve_preset(preset.c_str(), info.platform, info.format,
                                  1, &plan)) {
        return fail("unknown preset");
      }
      if (target.empty() && !plan.copy_original) target = plan.target_format;
      if (compression.empty()) compression = plan.compression;
      if (media.empty()) media = plan.media;
    }
    if (target.empty()) {
      std::cerr << "--convert requires --target or a --preset with a target\n";
      return 1;
    }
    OpenRomConversionOptions options{};
    options.target_format = target.c_str();
    if (!compression.empty()) options.compression = compression.c_str();
    const std::string platform = option_value(args, "--platform");
    if (!platform.empty()) options.force_platform = platform.c_str();
    if (!media.empty()) options.media = media.c_str();
    const std::string audio = option_value(args, "--audio-codec");
    if (!audio.empty()) options.audio_codec = audio.c_str();
    options.verify = has_flag(args, "--verify") ? 1 : 0;
    options.verify_after = has_flag(args, "--verify-after") ? 1 : 0;
    options.delete_source = has_flag(args, "--delete-source") ? 1 : 0;
    options.simd = simd_enabled(args) ? 1 : 0;

    OpenRomConversionResult result{};
    if (!openrom_convert(args[1].c_str(), output.c_str(), &options, &result,
                         nullptr, nullptr)) {
      return fail("conversion failed");
    }
    std::cout << "Converted: " << args[1] << "\n"
              << "Original size: " << result.original_size << "\n"
              << "Output size: " << result.output_size << "\n";
    return 0;
  }

  if (command == "--patch" && args.size() >= 4) {
    std::string out = args[3];
    if (out == "auto" || out == "-") {
      std::string naming = option_value(args, "--output-naming");
      if (naming.empty()) naming = openrom::patch_output_naming();
      out = openrom::patch_output_path(args[2], args[1], naming);
    }
    OpenRomPatchResult result{};
    if (!openrom_patch(args[1].c_str(), args[2].c_str(), out.c_str(),
                       has_flag(args, "--ignore-checksum") ? 1 : 0, &result)) {
      return fail("patch failed");
    }
    std::cout << "Patched (" << result.format << "): " << out << "\n";
    return 0;
  }

  if (command == "--build-patch" && args.size() >= 4) {
    const std::string format = option_value(args, "--format");
    if (format.empty()) {
      std::cerr << "--build-patch requires --format\n";
      return 1;
    }
    const std::string description = option_value(args, "--description");
    const std::string image_type = option_value(args, "--image-type");
    const bool dvd = image_type == "dvd" || image_type == "DVD";
    OpenRomPatchBuildResult result{};
    if (!openrom_build_patch(args[1].c_str(), args[2].c_str(), args[3].c_str(),
                             format.c_str(),
                             description.empty() ? nullptr : description.c_str(),
                             dvd ? 1 : 0, &result, nullptr, nullptr)) {
      return fail("patch build failed");
    }
    std::cout << "Built (" << result.format << "): " << result.output_path
              << "\nSize: " << result.output_size << " bytes\n";
    if (result.manifest_path[0]) {
      std::cout << "Manifest: " << result.manifest_path << "\n";
    }
    return 0;
  }

  if (command == "--build-patch-batch" && args.size() >= 4) {
    const std::string format = option_value(args, "--format");
    if (format.empty()) {
      std::cerr << "--build-patch-batch requires --format\n";
      return 1;
    }
    std::vector<std::string> modified;
    for (size_t i = 3; i < args.size(); ++i) {
      if (args[i].rfind("--", 0) == 0) break;
      modified.push_back(args[i]);
    }
    if (modified.empty()) {
      std::cerr << "--build-patch-batch requires at least one modified ROM\n";
      return 1;
    }
    const std::string description = option_value(args, "--description");
    const std::string image_type = option_value(args, "--image-type");
    const bool dvd = image_type == "dvd" || image_type == "DVD";
    std::vector<const char*> modified_ptrs;
    modified_ptrs.reserve(modified.size());
    for (const auto& path : modified) modified_ptrs.push_back(path.c_str());
    char* json = openrom_build_patch_batch(
        args[1].c_str(), modified_ptrs.data(),
        static_cast<int>(modified_ptrs.size()), args[2].c_str(), format.c_str(),
        description.empty() ? nullptr : description.c_str(), dvd ? 1 : 0,
        nullptr, nullptr);
    if (!json) return fail("patch batch build failed");
    std::cout << json << "\n";
    openrom_free_string(json);
    return 0;
  }

  if (command == "--patch-format" && args.size() >= 2) {
    char* value = openrom_patch_format(args[1].c_str());
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--compress" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    if (output.empty()) {
      std::cerr << "--compress requires --output\n";
      return 1;
    }
    const std::string format = option_value(args, "--format");
    const std::string level = option_value(args, "--level");
    OpenRomCompressionResult result{};
    if (!openrom_compress(args[1].c_str(), output.c_str(),
                          format.empty() ? nullptr : format.c_str(),
                          level.empty() ? nullptr : level.c_str(),
                          has_flag(args, "--delete-source") ? 1 : 0, &result,
                          nullptr, nullptr)) {
      return fail("compression failed");
    }
    std::cout << "Compressed: " << args[1] << "\n";
    return 0;
  }

  if (command == "--extract" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    if (output.empty()) {
      std::cerr << "--extract requires --output\n";
      return 1;
    }
    OpenRomCompressionResult result{};
    if (!openrom_extract_archive(args[1].c_str(), output.c_str(),
                                 has_flag(args, "--delete-source") ? 1 : 0,
                                 &result, nullptr, nullptr)) {
      return fail("extraction failed");
    }
    std::cout << "Extracted: " << args[1] << "\n";
    return 0;
  }

  if (command == "--tool" && args.size() >= 2) {
    char* value = openrom_tool_path(args[1].c_str());
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--simd-available") {
    std::cout << (openrom_tool_simd_available() ? "yes" : "no") << "\n";
    return 0;
  }

  if (command == "--extension" && args.size() >= 2) {
    char* value = openrom_extension(args[1].c_str());
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--output-name" && args.size() >= 3) {
    char* value = openrom_output_name(args[1].c_str(), args[2].c_str());
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--valid-targets" && args.size() >= 2) {
    char* value = openrom_valid_targets(args[1].c_str());
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--command-preview" && args.size() >= 3) {
    const char* filename = args.size() >= 4 ? args[3].c_str() : "game.iso";
    char* value =
        openrom_command_preview(args[1].c_str(), args[2].c_str(), filename);
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--human-bytes" && args.size() >= 2) {
    char* value = openrom_human_bytes(std::strtoll(args[1].c_str(), nullptr, 10));
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }


  if (command == "--mame-dat" && args.size() >= 2) {
    return emit_json(openrom_mame_dat_json(args[1].c_str()));
  }

  if (command == "--mame-audit" && args.size() >= 3) {
    return emit_json(openrom_mame_audit_json(
        args[1].c_str(), args[2].c_str(), has_flag(args, "--no-crc") ? 0 : 1,
        has_flag(args, "--no-missing-sets") ? 0 : 1,
        has_flag(args, "--only-present") ? 1 : 0,
        has_flag(args, "--include-bios") ? 1 : 0));
  }

  if (command == "--dat-header" && args.size() >= 2) {
    return emit_json(openrom_dat_header_json(args[1].c_str()));
  }

  if (command == "--scan-roms" && args.size() >= 2) {
    const auto dats = option_values(args, "--dat");
    std::vector<const char*> pointers;
    for (const auto& dat : dats) pointers.push_back(dat.c_str());
    char* scan = openrom_rom_scan_json(args[1].c_str(),
                                       pointers.empty() ? nullptr : pointers.data(),
                                       static_cast<int>(pointers.size()));
    if (!scan) return fail("ROM scan failed");
    const std::string scan_json = scan;
    if (has_flag(args, "--rename")) {
      char* renamed = openrom_rename_roms_json(
          scan_json.c_str(), has_flag(args, "--dry-run") ? 1 : 0);
      openrom_free_string(scan);
      return emit_json(renamed);
    }
    return emit_json(scan);
  }

  if (command == "--1g1r" && args.size() >= 2) {
    std::string priority = option_value(args, "--priority");
    if (priority.empty()) priority = "USA,Europe,Japan";
    return emit_json(openrom_1g1r_json(
        args[1].c_str(), priority.c_str(), has_flag(args, "--apply") ? 0 : 1,
        has_flag(args, "--apply") ? 1 : 0));
  }

  if (command == "--plugin-init" && args.size() >= 2) {
    const std::string id = option_value(args, "--id");
    const std::string name = option_value(args, "--name");
    const std::string category = option_value(args, "--category");
    return emit_json(openrom_plugin_init_json(
        args[1].c_str(), name.empty() ? nullptr : name.c_str(),
        id.empty() ? nullptr : id.c_str(),
        category.empty() ? nullptr : category.c_str(), openrom_version()));
  }

  if (command == "--plugin-validate" && args.size() >= 2) {
    return emit_json(
        openrom_plugin_validate_json(args[1].c_str(), openrom_version()));
  }

  if (command == "--plugin-pack" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    return emit_json(openrom_plugin_pack_json(
        args[1].c_str(), output.empty() ? nullptr : output.c_str(),
        openrom_version()));
  }

  if (command == "--plugin-install" && args.size() >= 2) {
    std::string plugins_dir = option_value(args, "--plugins-dir");
    if (plugins_dir.empty()) plugins_dir = "plugins";
    const std::string sha = option_value(args, "--sha256");
    const std::string id = option_value(args, "--id");
    const std::string version = option_value(args, "--version");
    return emit_json(openrom_plugin_install_json(
        args[1].c_str(), plugins_dir.c_str(),
        sha.empty() ? nullptr : sha.c_str(), id.empty() ? nullptr : id.c_str(),
        version.empty() ? nullptr : version.c_str(), openrom_version()));
  }

  if (command == "--plugin-list") {
    std::string plugins_dir = option_value(args, "--plugins-dir");
    if (plugins_dir.empty()) plugins_dir = "plugins";
    return emit_json(
        openrom_plugin_list_json(plugins_dir.c_str(), openrom_version()));
  }

  if (command == "--plugin-uninstall" && args.size() >= 2) {
    std::string plugins_dir = option_value(args, "--plugins-dir");
    if (plugins_dir.empty()) plugins_dir = "plugins";
    return emit_json(openrom_plugin_uninstall_json(plugins_dir.c_str(),
                                                   args[1].c_str()));
  }

  if (command == "--plugin-run" && args.size() >= 6) {
    const std::string output = option_value(args, "--output");
    if (output.empty()) {
      std::cerr << "--plugin-run requires --output <dir>\n";
      return 1;
    }
    std::string plugins_dir = option_value(args, "--plugins-dir");
    if (plugins_dir.empty()) plugins_dir = "plugins";
    const std::string cue = option_value(args, "--cue");
    return emit_json(openrom_plugin_run_json(
        plugins_dir.c_str(), args[1].c_str(), args[2].c_str(),
        args[3].c_str(), args[4].c_str(), output.c_str(),
        cue.empty() ? nullptr : cue.c_str()));
  }

  if (command == "--watch" && args.size() >= 3) {
    const std::string format = option_value(args, "--format");
    const std::string compression = option_value(args, "--compression");
    const std::string settle = option_value(args, "--settle");
    const int result = openrom_watch_folder_run(
        args[1].c_str(), args[2].c_str(),
        format.empty() ? nullptr : format.c_str(),
        compression.empty() ? nullptr : compression.c_str(),
        has_flag(args, "--verify") ? 1 : 0,
        has_flag(args, "--delete-source") ? 1 : 0,
        settle.empty() ? 3 : std::atoi(settle.c_str()),
        simd_enabled(args) ? 1 : 0);
    return result ? 0 : fail("watch folder failed");
  }

  std::cerr << "Unknown command: " << command << "\n\n";
  print_help();
  return 1;
}
