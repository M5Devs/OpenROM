#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "openrom.h"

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
      << "  --ipbin <file>                  Read Dreamcast IP.BIN fields\n"
      << "  --write-ipbin <in> <out> [--region-free] [--vga]\n"
      << "  --gdi <file>                    Parse a Dreamcast GDI (JSON)\n"
      << "  --extract-ipbin <gdi> <out>     Extract IP.BIN from a GDI\n"
      << "  --convert <file> --target <fmt> [--output <dir>] [--compression <level>]\n"
      << "                                  [--verify] [--simd] [--platform <p>]\n"
      << "                                  [--media cd|dvd] [--audio-codec <c>]\n"
      << "  --patch <patch> <rom> <out> [--ignore-checksum]\n"
      << "  --patch-format <patch>          Detect a patch format\n"
      << "  --dcp-build <orig> <mod> <out> [--no-xdelta]\n"
      << "  --dcp-apply <dcp> <disc> <out> [--ignore-checksum]\n"
      << "  --compress <file> --output <dir> [--format zip|7z] [--level fast|normal|ultra]\n"
      << "  --extract <archive> --output <dir> [--delete-source]\n"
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
    std::cout << "openrom-cli " << openrom_version() << "\n";
    return 0;
  }

  const std::string command = args[0];

  if (command == "--detect" && args.size() >= 2) {
    char* json = openrom_detect_file_json(args[1].c_str());
    const std::string text = json ? json : "";
    openrom_free_string(json);
    if (text.find("\"error\"") != std::string::npos) {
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
      if (text.find("\"error\"") != std::string::npos) {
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

  if (command == "--ipbin" && args.size() >= 2) {
    OpenRomIpbinInfo info{};
    if (!openrom_read_ipbin(args[1].c_str(), &info)) {
      return fail("IP.BIN read failed");
    }
    std::cout << "Hardware ID: " << info.hardware_id << "\n"
              << "Maker ID: " << info.maker_id << "\n"
              << "Product number: " << info.product_number << "\n"
              << "Product version: " << info.product_version << "\n"
              << "Release date: " << info.release_date << "\n"
              << "Boot filename: " << info.boot_filename << "\n"
              << "Software type: " << info.software_type << "\n"
              << "Region code: " << info.region_code << "\n"
              << "Peripherals: " << info.peripherals << "\n"
              << "Product name: " << info.product_name << "\n"
              << "Product name 2: " << info.product_name_2 << "\n"
              << "Regions: " << info.regions << "\n";
    return 0;
  }

  if (command == "--write-ipbin" && args.size() >= 3) {
    OpenRomIpbinInfo info{};
    if (!openrom_read_ipbin(args[1].c_str(), &info)) {
      return fail("IP.BIN read failed");
    }
    if (has_flag(args, "--region-free")) openrom_set_region_free(&info);
    if (has_flag(args, "--vga")) openrom_set_vga_enabled(&info);
    if (!openrom_write_ipbin(&info, args[2].c_str())) {
      return fail("IP.BIN write failed");
    }
    std::cout << args[2] << "\n";
    return 0;
  }

  if (command == "--gdi" && args.size() >= 2) {
    char* json = openrom_parse_gdi_json(args[1].c_str());
    const std::string text = json ? json : "";
    openrom_free_string(json);
    std::cout << text << "\n";
    return 0;
  }

  if (command == "--extract-ipbin" && args.size() >= 3) {
    unsigned char buffer[2048]{};
    const int written =
        openrom_extract_ipbin_from_gdi(args[1].c_str(), buffer, sizeof(buffer));
    if (written < 0) return fail("IP.BIN extraction failed");
    std::ofstream out(args[2], std::ios::binary | std::ios::trunc);
    if (!out) return fail("cannot write output");
    out.write(reinterpret_cast<const char*>(buffer), written);
    std::cout << args[2] << "\n";
    return 0;
  }


  if (command == "--convert" && args.size() >= 2) {
    const std::string output = option_value(args, "--output");
    const std::string target = option_value(args, "--target");
    if (output.empty() || target.empty()) {
      std::cerr << "--convert requires --target and --output\n";
      return 1;
    }
    OpenRomConversionOptions options{};
    options.target_format = target.c_str();
    const std::string compression = option_value(args, "--compression");
    if (!compression.empty()) options.compression = compression.c_str();
    const std::string platform = option_value(args, "--platform");
    if (!platform.empty()) options.force_platform = platform.c_str();
    const std::string media = option_value(args, "--media");
    if (!media.empty()) options.media = media.c_str();
    const std::string audio = option_value(args, "--audio-codec");
    if (!audio.empty()) options.audio_codec = audio.c_str();
    options.verify = has_flag(args, "--verify") ? 1 : 0;
    options.simd = has_flag(args, "--simd") ? 1 : 0;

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
    OpenRomPatchResult result{};
    if (!openrom_patch(args[1].c_str(), args[2].c_str(), args[3].c_str(),
                       has_flag(args, "--ignore-checksum") ? 1 : 0, &result)) {
      return fail("patch failed");
    }
    std::cout << "Patched (" << result.format << "): " << args[3] << "\n";
    return 0;
  }

  if (command == "--patch-format" && args.size() >= 2) {
    char* value = openrom_patch_format(args[1].c_str());
    std::cout << (value ? value : "") << "\n";
    openrom_free_string(value);
    return 0;
  }

  if (command == "--dcp-build" && args.size() >= 4) {
    OpenRomDcpResult result{};
    if (!openrom_dcp_build(args[1].c_str(), args[2].c_str(), args[3].c_str(),
                           has_flag(args, "--no-xdelta") ? 0 : 1, &result)) {
      return fail("DCP build failed");
    }
    std::cout << "DCP built: " << args[3] << "\n";
    return 0;
  }

  if (command == "--dcp-apply" && args.size() >= 4) {
    OpenRomDcpResult result{};
    if (!openrom_dcp_apply(args[1].c_str(), args[2].c_str(), args[3].c_str(),
                           has_flag(args, "--ignore-checksum") ? 1 : 0,
                           &result)) {
      return fail("DCP apply failed");
    }
    std::cout << "Files patched: " << result.files_patched << "\n"
              << "xdelta applied: " << result.xdelta_applied << "\n"
              << "IP.BIN replaced: " << (result.ipbin_replaced ? "yes" : "no")
              << "\n";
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

  std::cerr << "Unknown command: " << command << "\n\n";
  print_help();
  return 1;
}
