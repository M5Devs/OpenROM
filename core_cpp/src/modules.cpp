#include "modules.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <regex>
#include <sstream>
#include <stdexcept>

#include "common.h"

namespace openrom {
namespace {

std::string pad2(int value) {
  char buffer[8];
  std::snprintf(buffer, sizeof(buffer), "%02d", value);
  return buffer;
}

std::string sectors_to_msf(int64_t sectors) {
  const int64_t mm = sectors / (75 * 60);
  const int64_t rem = sectors % (75 * 60);
  const int64_t ss = rem / 75;
  const int64_t ff = rem % 75;
  char buffer[32];
  std::snprintf(buffer, sizeof(buffer), "%02lld:%02lld:%02lld",
                static_cast<long long>(mm), static_cast<long long>(ss),
                static_cast<long long>(ff));
  return buffer;
}

int64_t msf_to_sectors(const std::string& msf) {
  int mm = 0, ss = 0, ff = 0;
  std::sscanf(msf.c_str(), "%d:%d:%d", &mm, &ss, &ff);
  return static_cast<int64_t>(mm) * 60 * 75 + static_cast<int64_t>(ss) * 75 + ff;
}

int sector_size(const std::string& mode) {
  const std::string upper = upper_ascii(mode);
  if (upper.find("2048") != std::string::npos) return 2048;
  if (upper.find("2336") != std::string::npos) return 2336;
  return 2352;
}

std::vector<std::string> split_lines(const std::string& text) {
  std::vector<std::string> lines;
  std::string current;
  for (size_t i = 0; i < text.size(); ++i) {
    const char c = text[i];
    if (c == '\r' || c == '\n') {
      lines.push_back(current);
      current.clear();
      if (c == '\r' && i + 1 < text.size() && text[i + 1] == '\n') ++i;
    } else {
      current.push_back(c);
    }
  }
  if (!current.empty()) lines.push_back(current);
  return lines;
}

std::string strip_quotes(const std::string& value) {
  if (value.size() >= 2) {
    const char first = value.front();
    const char last = value.back();
    if ((first == '"' && last == '"') || (first == '\'' && last == '\'')) {
      return value.substr(1, value.size() - 2);
    }
  }
  return value;
}

std::string base_stem(const std::string& filename) {
  const auto dot = filename.find_last_of('.');
  return dot == std::string::npos ? filename : filename.substr(0, dot);
}

}  // namespace

std::vector<CueTrack> parse_cue(const std::string& cue_path) {
  const fs::path cue = from_utf8(cue_path);
  if (!path_exists(cue)) {
    throw std::runtime_error("CUE file not found: " + cue_path);
  }
  const auto bytes = read_file(cue);
  std::string content(bytes.begin(), bytes.end());
  if (content.size() >= 3 && static_cast<uint8_t>(content[0]) == 0xEF &&
      static_cast<uint8_t>(content[1]) == 0xBB &&
      static_cast<uint8_t>(content[2]) == 0xBF) {
    content.erase(0, 3);
  }

  const fs::path cue_dir = fs::weakly_canonical(cue).parent_path();
  const std::regex file_re(
      R"(^\s*FILE\s+(.+?)\s+(BINARY|WAVE|MP3|AIFF|MOTOROLA)\s*$)",
      std::regex::icase);
  const std::regex track_re(R"(TRACK\s+(\d+)\s+([^\s]+))", std::regex::icase);
  const std::regex index_re(R"(INDEX\s+(\d+)\s+(\d{2}:\d{2}:\d{2}))",
                            std::regex::icase);

  std::vector<CueTrack> tracks;
  std::string current_file;
  for (const auto& raw_line : split_lines(content)) {
    const std::string line = trim(raw_line);
    std::smatch match;
    if (std::regex_match(line, match, file_re)) {
      const std::string name = strip_quotes(trim(match[1].str()));
      const std::string type = upper_ascii(match[2].str());
      if (type != "BINARY") {
        throw std::runtime_error("Unsupported FILE type \"" + type +
                                 "\" in CUE (only BINARY is supported): " +
                                 cue_path);
      }
      current_file = to_utf8(fs::weakly_canonical(cue_dir / from_utf8(name)));
      continue;
    }
    if (std::regex_search(line, match, track_re)) {
      CueTrack track;
      track.track_number = std::stoi(match[1].str());
      track.mode = match[2].str();
      track.file = current_file;
      track.rel_file = current_file.empty() ? "" : basename(from_utf8(current_file));
      tracks.push_back(track);
      continue;
    }
    if (std::regex_search(line, match, index_re) && !tracks.empty()) {
      tracks.back().indexes.push_back(
          CueIndex{std::stoi(match[1].str()), match[2].str()});
    }
  }
  return tracks;
}

BinMergeResult merge_bins(const std::string& cue_path, const std::string& output_dir,
                          void (*callback)(double, void*), void* user_data) {
  const fs::path cue = from_utf8(cue_path);
  if (!path_exists(cue)) {
    throw std::runtime_error("CUE file not found: " + cue_path);
  }
  const fs::path cue_dir = fs::weakly_canonical(cue).parent_path();
  const fs::path target_dir =
      output_dir.empty() ? cue_dir : from_utf8(output_dir);
  fs::create_directories(target_dir);

  const auto tracks = parse_cue(cue_path);
  if (tracks.empty()) {
    throw std::runtime_error("No tracks found in CUE file: " + cue_path);
  }
  for (const auto& track : tracks) {
    if (track.file.empty() || !path_exists(from_utf8(track.file))) {
      throw std::runtime_error("Referenced BIN file not found: " + track.file);
    }
  }

  const std::string cue_name = basename(cue);
  const std::string stem = base_stem(cue_name);
  const std::string merged_bin_name = stem + "_merged.bin";
  const std::string merged_cue_name = stem + "_merged.cue";
  const fs::path merged_bin_path = target_dir / merged_bin_name;
  const fs::path merged_cue_path = target_dir / merged_cue_name;

  int64_t total_bytes = 0;
  for (const auto& track : tracks) {
    total_bytes += static_cast<int64_t>(path_size(from_utf8(track.file)));
  }
  int64_t bytes_written = 0;
  int64_t accumulated_sectors = 0;

  struct NewTrack {
    int number;
    std::string mode;
    std::vector<CueIndex> indexes;
  };
  std::vector<NewTrack> new_tracks;

  std::ofstream out(merged_bin_path, std::ios::binary | std::ios::trunc);
  if (!out) {
    throw std::runtime_error("Cannot write merged BIN: " + to_utf8(merged_bin_path));
  }

  for (const auto& track : tracks) {
    const int sec_size = sector_size(track.mode);
    const int64_t track_bytes = static_cast<int64_t>(path_size(from_utf8(track.file)));
    const int64_t sectors_in_file = track_bytes / sec_size;

    std::vector<CueIndex> computed;
    if (!track.indexes.empty()) {
      for (const auto& index : track.indexes) {
        computed.push_back(
            CueIndex{index.number,
                     sectors_to_msf(accumulated_sectors + msf_to_sectors(index.msf))});
      }
    } else {
      computed.push_back(CueIndex{1, sectors_to_msf(accumulated_sectors)});
    }
    new_tracks.push_back(NewTrack{track.track_number, track.mode, computed});
    accumulated_sectors += sectors_in_file;

    std::ifstream in(from_utf8(track.file), std::ios::binary);
    if (!in) {
      throw std::runtime_error("Referenced BIN file not found: " + track.file);
    }
    std::vector<char> buffer(1024 * 1024);
    while (in) {
      in.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
      const auto got = in.gcount();
      if (got <= 0) break;
      out.write(buffer.data(), got);
      bytes_written += got;
      if (callback && total_bytes > 0) {
        callback(static_cast<double>(bytes_written) /
                     static_cast<double>(total_bytes) * 100.0,
                 user_data);
      }
    }
  }
  out.close();
  if (callback) callback(100.0, user_data);

  std::ostringstream cue_text;
  cue_text << "FILE \"" << merged_bin_name << "\" BINARY\n";
  for (const auto& track : new_tracks) {
    cue_text << "  TRACK " << pad2(track.number) << " " << track.mode << "\n";
    for (const auto& index : track.indexes) {
      cue_text << "    INDEX " << pad2(index.number) << " " << index.msf << "\n";
    }
  }
  std::ofstream cue_out(merged_cue_path, std::ios::binary | std::ios::trunc);
  if (!cue_out) {
    throw std::runtime_error("Cannot write merged CUE: " + to_utf8(merged_cue_path));
  }
  const std::string cue_body = cue_text.str();
  cue_out.write(cue_body.data(), static_cast<std::streamsize>(cue_body.size()));
  cue_out.close();

  return BinMergeResult{to_utf8(merged_bin_path), to_utf8(merged_cue_path)};
}

std::string detect_bin_mode(const std::string& bin_path) {
  static const uint8_t sync[12] = {0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                   0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00};
  const auto header = read_prefix(from_utf8(bin_path), 32);
  if (header.size() >= 16 && std::memcmp(header.data(), sync, sizeof(sync)) == 0) {
    if (header[15] == 1) return "MODE1/2352";
    if (header[15] == 2) return "MODE2/2352";
  }
  if (header.size() >= 28 &&
      std::memcmp(header.data() + 16, sync, sizeof(sync)) == 0) {
    return "MODE2/2352";
  }
  const uint64_t size = path_size(from_utf8(bin_path));
  if (size % 2352 == 0) return "MODE2/2352";
  if (size % 2048 == 0) return "MODE1/2048";
  return "MODE2/2352";
}

std::string generate_cue(const std::string& bin_path, const std::string& output_dir) {
  const fs::path bin = from_utf8(bin_path);
  if (!path_exists(bin)) {
    throw std::runtime_error("BIN file not found: " + bin_path);
  }
  const fs::path target_dir =
      output_dir.empty() ? fs::weakly_canonical(bin).parent_path()
                         : from_utf8(output_dir);
  fs::create_directories(target_dir);
  const std::string bin_name = basename(bin);
  const std::string cue_path = to_utf8(target_dir / (base_stem(bin_name) + ".cue"));
  const std::string mode = detect_bin_mode(bin_path);

  std::ostringstream content;
  content << "FILE \"" << bin_name << "\" BINARY\n";
  content << "  TRACK 01 " << mode << "\n";
  content << "    INDEX 01 00:00:00\n";

  std::ofstream out(from_utf8(cue_path), std::ios::binary | std::ios::trunc);
  if (!out) {
    throw std::runtime_error("Cannot write CUE: " + cue_path);
  }
  const std::string body = content.str();
  out.write(body.data(), static_cast<std::streamsize>(body.size()));
  return cue_path;
}

namespace {

bool verify_snes_internal_header(const std::vector<uint8_t>& data, size_t offset) {
  if (data.size() < offset + 0x40) return false;
  const int complement = data[offset + 0x1C] | (data[offset + 0x1D] << 8);
  const int checksum = data[offset + 0x1E] | (data[offset + 0x1F] << 8);
  return ((checksum ^ complement) == 0xFFFF) && complement != 0;
}

std::string latin1_to_utf8(const std::vector<uint8_t>& bytes) {
  std::string out;
  out.reserve(bytes.size() * 2);
  for (uint8_t value : bytes) {
    if (value < 0x80) {
      out.push_back(static_cast<char>(value));
    } else {
      out.push_back(static_cast<char>(0xC0 | (value >> 6)));
      out.push_back(static_cast<char>(0x80 | (value & 0x3F)));
    }
  }
  return out;
}

std::vector<uint8_t> utf8_to_latin1(const std::string& text) {
  std::vector<uint8_t> out;
  out.reserve(text.size());
  for (size_t i = 0; i < text.size();) {
    const unsigned char c = static_cast<unsigned char>(text[i]);
    uint32_t codepoint = 0;
    size_t length = 1;
    if (c < 0x80) {
      codepoint = c;
    } else if ((c & 0xE0) == 0xC0 && i + 1 < text.size()) {
      codepoint = ((c & 0x1F) << 6) |
                  (static_cast<unsigned char>(text[i + 1]) & 0x3F);
      length = 2;
    } else if ((c & 0xF0) == 0xE0 && i + 2 < text.size()) {
      codepoint = ((c & 0x0F) << 12) |
                  ((static_cast<unsigned char>(text[i + 1]) & 0x3F) << 6) |
                  (static_cast<unsigned char>(text[i + 2]) & 0x3F);
      length = 3;
    } else if ((c & 0xF8) == 0xF0 && i + 3 < text.size()) {
      codepoint = ((c & 0x07) << 18) |
                  ((static_cast<unsigned char>(text[i + 1]) & 0x3F) << 12) |
                  ((static_cast<unsigned char>(text[i + 2]) & 0x3F) << 6) |
                  (static_cast<unsigned char>(text[i + 3]) & 0x3F);
      length = 4;
    } else {
      codepoint = '?';
    }
    out.push_back(codepoint <= 0xFF ? static_cast<uint8_t>(codepoint)
                                    : static_cast<uint8_t>('?'));
    i += length;
  }
  return out;
}

std::vector<uint8_t> utf8_to_ascii(const std::string& text) {
  std::vector<uint8_t> out;
  out.reserve(text.size());
  for (unsigned char c : text) {
    out.push_back(c < 0x80 ? c : static_cast<uint8_t>('?'));
  }
  return out;
}

struct IpbinFieldDef {
  int offset;
  int length;
  const char* name;
};

const IpbinFieldDef kIpbinFields[] = {
    {0x00, 16, "hardware_id"},    {0x10, 16, "maker_id"},
    {0x20, 10, "product_number"}, {0x2A, 6, "product_version"},
    {0x30, 8, "release_date"},    {0x38, 8, "boot_filename"},
    {0x40, 16, "software_type"},  {0x50, 8, "region_code"},
    {0x58, 8, "peripherals"},     {0x60, 16, "product_name"},
    {0x70, 16, "product_name_2"}};

}  // namespace

std::optional<HeaderInfo> detect_header(const std::string& path) {
  const fs::path file = from_utf8(path);
  if (!path_exists(file)) return std::nullopt;
  const std::string ext = lower_ascii(to_utf8(file.extension()));
  std::string system;
  if (ext == ".nes") {
    system = "NES";
  } else if (ext == ".smc" || ext == ".sfc" || ext == ".fig" || ext == ".swc") {
    system = "SNES";
  } else if (ext == ".gb" || ext == ".gbc") {
    system = "GB/GBC";
  } else if (ext == ".gba") {
    system = "GBA";
  } else {
    return std::nullopt;
  }

  const int64_t size = static_cast<int64_t>(path_size(file));
  if (system == "NES") {
    const auto magic = read_prefix(file, 4);
    const bool has_header = magic.size() == 4 && magic[0] == 0x4E &&
                            magic[1] == 0x45 && magic[2] == 0x53 &&
                            magic[3] == 0x1A;
    return HeaderInfo{"NES", has_header ? 16 : 0, has_header, "certain"};
  }
  if (system == "SNES") {
    const int rem = static_cast<int>(size % 1024);
    const auto header_data = read_prefix(file, 0x10200);
    const bool copier = verify_snes_internal_header(header_data, 0x81C0) ||
                        verify_snes_internal_header(header_data, 0x101C0);
    const bool clean = verify_snes_internal_header(header_data, 0x7FC0) ||
                       verify_snes_internal_header(header_data, 0xFFC0);
    if (copier) return HeaderInfo{"SNES", 512, true, "certain"};
    if (clean) return HeaderInfo{"SNES", 0, false, "certain"};
    if (rem == 512) return HeaderInfo{"SNES", 512, true, "likely"};
    if (rem == 0) return HeaderInfo{"SNES", 0, false, "certain"};
    return HeaderInfo{"SNES", 0, false, "unlikely"};
  }
  if (system == "GB/GBC") {
    const int rem = static_cast<int>(size % 1024);
    if (rem == 512) return HeaderInfo{"GB/GBC", 512, true, "certain"};
    if (rem == 0) return HeaderInfo{"GB/GBC", 0, false, "certain"};
    return HeaderInfo{"GB/GBC", 0, false, "likely"};
  }
  return HeaderInfo{"GBA", 0, false, "certain"};
}

std::string remove_header(const std::string& path, const std::string& output_dir,
                          bool backup) {
  const fs::path file = from_utf8(path);
  if (!path_exists(file)) {
    throw std::runtime_error("ROM file not found: " + path);
  }
  const auto info = detect_header(path);
  const fs::path target_dir =
      output_dir.empty() ? fs::weakly_canonical(file).parent_path()
                         : from_utf8(output_dir);
  fs::create_directories(target_dir);
  const fs::path clean = target_dir / file.filename();

  if (backup && fs::weakly_canonical(clean) == fs::weakly_canonical(file)) {
    const fs::path bak = fs::path(path + ".bak");
    if (!path_exists(bak)) {
      std::error_code ec;
      fs::copy_file(file, bak, fs::copy_options::overwrite_existing, ec);
    }
  }

  const bool has_header = info && info->has_header && info->header_size > 0;
  if (!has_header) {
    if (fs::weakly_canonical(clean) != fs::weakly_canonical(file)) {
      std::error_code ec;
      fs::copy_file(file, clean, fs::copy_options::overwrite_existing, ec);
    }
    return to_utf8(clean);
  }

  const fs::path temp = fs::path(to_utf8(clean) + ".tmp");
  {
    std::ifstream in(file, std::ios::binary);
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    if (!in || !out) {
      throw std::runtime_error("Failed to remove header: " + path);
    }
    in.seekg(info->header_size);
    std::vector<char> buffer(1024 * 1024);
    while (in) {
      in.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
      const auto got = in.gcount();
      if (got <= 0) break;
      out.write(buffer.data(), got);
    }
  }
  std::error_code ec;
  fs::rename(temp, clean, ec);
  if (ec) {
    fs::copy_file(temp, clean, fs::copy_options::overwrite_existing, ec);
    fs::remove(temp, ec);
  }
  return to_utf8(clean);
}

IpbinInfo read_ipbin(const std::string& path) {
  const fs::path file = from_utf8(path);
  if (!path_exists(file)) {
    throw std::runtime_error("IP.BIN not found: " + path);
  }
  const auto data = read_file(file);
  if (data.size() < 2048) {
    throw std::runtime_error("File too small to be IP.BIN: " +
                             std::to_string(data.size()) +
                             " bytes (need 2048)");
  }
  const std::string hardware_raw(reinterpret_cast<const char*>(data.data()), 16);
  const std::string hardware = trim_right(hardware_raw);
  if (hardware.find("SEGA") == std::string::npos) {
    throw std::runtime_error("Not a valid Dreamcast IP.BIN (hardware_id: \"" +
                             hardware + "\")");
  }

  IpbinInfo info;
  info.raw.assign(data.begin(), data.begin() + 2048);
  info.hardware_id = hardware;
  for (const auto& field : kIpbinFields) {
    const std::vector<uint8_t> raw(data.begin() + field.offset,
                                   data.begin() + field.offset + field.length);
    std::string decoded =
        (std::string(field.name) == "product_name" ||
         std::string(field.name) == "product_name_2")
            ? latin1_to_utf8(raw)
            : std::string(raw.begin(), raw.end());
    decoded = trim_right(decoded);
    const std::string name(field.name);
    if (name == "maker_id") info.maker_id = decoded;
    else if (name == "product_number") info.product_number = decoded;
    else if (name == "product_version") info.product_version = decoded;
    else if (name == "release_date") info.release_date = decoded;
    else if (name == "boot_filename") info.boot_filename = decoded;
    else if (name == "software_type") info.software_type = decoded;
    else if (name == "region_code") info.region_code = decoded;
    else if (name == "peripherals") info.peripherals = decoded;
    else if (name == "product_name") info.product_name = decoded;
    else if (name == "product_name_2") info.product_name_2 = decoded;
  }
  for (const char code : std::string("JUE")) {
    if (info.region_code.find(code) != std::string::npos) {
      if (code == 'J') info.regions.push_back("Japan");
      if (code == 'U') info.regions.push_back("USA");
      if (code == 'E') info.regions.push_back("Europe");
    }
  }
  return info;
}

void write_ipbin(const IpbinInfo& info, const std::string& output_path) {
  if (info.raw.size() < 2048) {
    throw std::runtime_error(
        "fields must contain valid _raw buffer of 2048 bytes");
  }
  std::vector<uint8_t> data(info.raw.begin(), info.raw.begin() + 2048);

  for (const auto& field : kIpbinFields) {
    const std::string name(field.name);
    const std::string* value = nullptr;
    if (name == "hardware_id") value = &info.hardware_id;
    else if (name == "maker_id") value = &info.maker_id;
    else if (name == "product_number") value = &info.product_number;
    else if (name == "product_version") value = &info.product_version;
    else if (name == "release_date") value = &info.release_date;
    else if (name == "boot_filename") value = &info.boot_filename;
    else if (name == "software_type") value = &info.software_type;
    else if (name == "region_code") value = &info.region_code;
    else if (name == "peripherals") value = &info.peripherals;
    else if (name == "product_name") value = &info.product_name;
    else if (name == "product_name_2") value = &info.product_name_2;
    if (!value) continue;

    const bool latin1 = name == "product_name" || name == "product_name_2";
    const std::vector<uint8_t> encoded =
        latin1 ? utf8_to_latin1(*value) : utf8_to_ascii(*value);
    std::vector<uint8_t> padded(static_cast<size_t>(field.length), 0x20);
    for (size_t i = 0; i < padded.size() && i < encoded.size(); ++i) {
      padded[i] = encoded[i];
    }
    for (int i = 0; i < field.length; ++i) {
      data[field.offset + i] = padded[static_cast<size_t>(i)];
    }
  }

  if (!info.regions.empty()) {
    std::string codes;
    for (const char code : std::string("JUE")) {
      const char* name = code == 'J' ? "Japan" : (code == 'U' ? "USA" : "Europe");
      if (std::find(info.regions.begin(), info.regions.end(), name) !=
          info.regions.end()) {
        codes.push_back(code);
      }
    }
    std::vector<uint8_t> padded(8, 0x20);
    for (size_t i = 0; i < padded.size() && i < codes.size(); ++i) {
      padded[i] = static_cast<uint8_t>(codes[i]);
    }
    for (int i = 0; i < 8; ++i) data[0x50 + i] = padded[static_cast<size_t>(i)];
  }

  std::ofstream out(from_utf8(output_path), std::ios::binary | std::ios::trunc);
  if (!out) {
    throw std::runtime_error("Cannot write IP.BIN: " + output_path);
  }
  out.write(reinterpret_cast<const char*>(data.data()),
            static_cast<std::streamsize>(data.size()));
}

void set_region_free(IpbinInfo& info) {
  info.regions = {"Japan", "USA", "Europe"};
}

void set_vga_enabled(IpbinInfo& info) {
  int flags = 0;
  try {
    flags = static_cast<int>(std::stoul(trim(info.peripherals), nullptr, 16));
  } catch (...) {
    flags = 0;
  }
  flags |= (1 << 4);
  char buffer[32];
  std::snprintf(buffer, sizeof(buffer), "%08X", flags);
  info.peripherals = buffer;
}


std::vector<GdiTrack> parse_gdi(const std::string& gdi_path) {
  const fs::path file = from_utf8(gdi_path);
  if (!path_exists(file)) {
    throw std::runtime_error("GDI file not found: " + gdi_path);
  }
  std::ifstream in(file);
  if (!in) {
    throw std::runtime_error("GDI file not found: " + gdi_path);
  }
  std::vector<std::string> lines;
  std::string line;
  while (std::getline(in, line)) {
    if (!trim(line).empty()) lines.push_back(line);
  }
  std::vector<GdiTrack> tracks;
  if (lines.empty()) return tracks;
  const fs::path gdi_dir = fs::weakly_canonical(file).parent_path();
  for (size_t i = 1; i < lines.size(); ++i) {
    std::istringstream iss(lines[i]);
    std::vector<std::string> parts;
    std::string token;
    while (iss >> token) parts.push_back(token);
    if (parts.size() < 5) continue;
    try {
      GdiTrack track;
      track.number = std::stoi(parts[0]);
      track.lba = std::stoi(parts[1]);
      track.track_type = std::stoi(parts[2]);
      track.sector_size = std::stoi(parts[3]);
      std::string name = parts[4];
      name = strip_quotes(name);
      const fs::path track_path = gdi_dir / from_utf8(name);
      track.filename = to_utf8(track_path);
      track.filesize = path_exists(track_path)
                           ? static_cast<int64_t>(path_size(track_path))
                           : 0;
      tracks.push_back(track);
    } catch (...) {
    }
  }
  return tracks;
}

std::vector<uint8_t> extract_ipbin_from_gdi(const std::string& gdi_path) {
  const auto tracks = parse_gdi(gdi_path);
  std::vector<GdiTrack> data_tracks;
  for (const auto& track : tracks) {
    if (track.track_type == 4) data_tracks.push_back(track);
  }
  if (data_tracks.empty()) {
    throw std::runtime_error("No data tracks found in GDI.");
  }
  std::vector<GdiTrack> hd_tracks;
  for (const auto& track : data_tracks) {
    if (track.lba >= 45000) hd_tracks.push_back(track);
  }
  if (hd_tracks.empty()) hd_tracks = data_tracks;
  const GdiTrack& track = hd_tracks.front();
  if (!path_exists(from_utf8(track.filename))) {
    throw std::runtime_error("Track file not found: " + track.filename);
  }
  std::ifstream in(from_utf8(track.filename), std::ios::binary);
  if (!in) {
    throw std::runtime_error("Track file not found: " + track.filename);
  }
  if (track.sector_size == 2352) {
    std::vector<uint8_t> sector(2352);
    in.read(reinterpret_cast<char*>(sector.data()),
            static_cast<std::streamsize>(sector.size()));
    if (in.gcount() < 2352) {
      throw std::runtime_error("Track file too small to read sector.");
    }
    return std::vector<uint8_t>(sector.begin() + 16, sector.begin() + 16 + 2048);
  }
  std::vector<uint8_t> data(2048);
  in.read(reinterpret_cast<char*>(data.data()),
          static_cast<std::streamsize>(data.size()));
  if (in.gcount() < 2048) {
    throw std::runtime_error("Track file too small to read 2048 bytes.");
  }
  return data;
}

std::string gdi_json(const std::string& gdi_path) {
  const auto tracks = parse_gdi(gdi_path);
  std::ostringstream os;
  os << "[";
  for (size_t i = 0; i < tracks.size(); ++i) {
    if (i) os << ",";
    const auto& track = tracks[i];
    os << "{";
    os << "\"number\":" << track.number << ",";
    os << "\"lba\":" << track.lba << ",";
    os << "\"type\":" << json_string(track.track_type == 4 ? "Data" : "Audio")
       << ",";
    os << "\"sector_size\":" << track.sector_size << ",";
    os << "\"filename\":"
       << json_string(basename(from_utf8(track.filename))) << ",";
    os << "\"filesize\":" << track.filesize;
    os << "}";
  }
  os << "]";
  return os.str();
}

}  // namespace openrom
