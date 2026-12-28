#include "modules.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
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

std::string generate_m3u(const std::vector<std::string>& disc_paths,
                         const std::string& output_dir, bool relative_paths) {
  if (disc_paths.empty())
    throw std::runtime_error("Select at least one disc image.");
  struct Disc {
    fs::path path;
    int number;
  };
  const std::regex disc_number(R"((?:disc|disk|cd)[\s_-]*(\d+))",
                               std::regex::icase);
  std::vector<Disc> discs;
  discs.reserve(disc_paths.size());
  for (size_t i = 0; i < disc_paths.size(); ++i) {
    const fs::path path = from_utf8(disc_paths[i]);
    if (!fs::is_regular_file(path))
      throw std::runtime_error("Disc image not found: " + disc_paths[i]);
    std::smatch match;
    const std::string name = to_utf8(path.filename());
    int number = std::numeric_limits<int>::max();
    if (std::regex_search(name, match, disc_number))
      number = std::stoi(match[1].str());
    discs.push_back({path, number});
  }
  std::stable_sort(discs.begin(), discs.end(), [](const Disc& a, const Disc& b) {
    return a.number < b.number;
  });

  std::string stem = base_stem(to_utf8(discs.front().path.filename()));
  stem = std::regex_replace(stem, disc_number, "");
  stem = std::regex_replace(stem, std::regex(R"(\(\s*\))"), "");
  stem = trim(stem);
  if (stem.empty()) stem = base_stem(to_utf8(discs.front().path.filename()));
  const fs::path directory = output_dir.empty()
      ? fs::weakly_canonical(discs.front().path).parent_path()
      : from_utf8(output_dir);
  std::error_code ec;
  fs::create_directories(directory, ec);
  if (ec) throw std::runtime_error("Cannot create M3U output folder: " + ec.message());
  const fs::path playlist = directory / from_utf8(stem + ".m3u");
  std::ofstream output(playlist, std::ios::binary | std::ios::trunc);
  if (!output) throw std::runtime_error("Cannot write M3U playlist: " + to_utf8(playlist));
  const fs::path playlist_directory = fs::weakly_canonical(directory);
  for (const Disc& disc : discs) {
    fs::path entry = fs::weakly_canonical(disc.path);
    if (relative_paths) {
      const fs::path relative = entry.lexically_relative(playlist_directory);
      if (!relative.empty()) entry = relative;
    }
    output << to_utf8(entry) << '\n';
  }
  if (!output) throw std::runtime_error("Failed writing M3U playlist: " + to_utf8(playlist));
  return to_utf8(playlist);
}

namespace {

bool verify_snes_internal_header(const std::vector<uint8_t>& data, size_t offset) {
  if (data.size() < offset + 0x40) return false;
  const int complement = data[offset + 0x1C] | (data[offset + 0x1D] << 8);
  const int checksum = data[offset + 0x1E] | (data[offset + 0x1F] << 8);
  return ((checksum ^ complement) == 0xFFFF) && complement != 0;
}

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

std::string add_header(const std::string& path, const std::string& output_dir,
                       const std::string& header_type, bool backup) {
  const fs::path file = from_utf8(path);
  if (!path_exists(file)) {
    throw std::runtime_error("ROM file not found: " + path);
  }
  const std::string type = lower_ascii(trim(header_type));
  std::vector<uint8_t> header;
  if (type == "smc" || type == "snes" || type == "sfc") {
    header.assign(512, 0);
  } else if (type == "ines" || type == "nes") {
    header.assign(16, 0);
    header[0] = 'N';
    header[1] = 'E';
    header[2] = 'S';
    header[3] = 0x1A;
  } else if (type == "fds" || type == "fwnes") {
    header.assign(16, 0);
    header[0] = 'F';
    header[1] = 'D';
    header[2] = 'S';
    header[3] = 0x1A;
    const uint64_t size = path_size(file);
    header[4] = static_cast<uint8_t>((size / 65500) & 0xFF);
  } else if (type == "lnx" || type == "lynx") {
    header.assign(64, 0);
    header[0] = 'L';
    header[1] = 'Y';
    header[2] = 'N';
    header[3] = 'X';
    const uint64_t pages = (path_size(file) + 0xFF) / 0x100;
    header[4] = static_cast<uint8_t>(pages & 0xFF);
    header[5] = static_cast<uint8_t>((pages >> 8) & 0xFF);
  } else {
    throw std::runtime_error(
        "Unknown header type '" + header_type +
        "' (expected smc, ines, fds or lnx).");
  }

  const fs::path target_dir =
      output_dir.empty() ? fs::weakly_canonical(file).parent_path()
                         : from_utf8(output_dir);
  fs::create_directories(target_dir);
  const fs::path target = target_dir / file.filename();

  if (backup && fs::weakly_canonical(target) == fs::weakly_canonical(file)) {
    const fs::path bak = fs::path(path + ".bak");
    if (!path_exists(bak)) {
      std::error_code ec;
      fs::copy_file(file, bak, fs::copy_options::overwrite_existing, ec);
    }
  }

  const fs::path temp = fs::path(to_utf8(target) + ".tmp");
  {
    std::ifstream in(file, std::ios::binary);
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    if (!in || !out) {
      throw std::runtime_error("Failed to add header: " + path);
    }
    out.write(reinterpret_cast<const char*>(header.data()),
              static_cast<std::streamsize>(header.size()));
    std::vector<char> buffer(1024 * 1024);
    while (in) {
      in.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
      const auto got = in.gcount();
      if (got <= 0) break;
      out.write(buffer.data(), got);
    }
  }
  std::error_code ec;
  fs::rename(temp, target, ec);
  if (ec) {
    fs::copy_file(temp, target, fs::copy_options::overwrite_existing, ec);
    fs::remove(temp, ec);
  }
  return to_utf8(target);
}

namespace {

// Reads the ROM-size field (big-endian u32) at NDS header offset 0x10C.
uint32_t nds_rom_size(const std::vector<uint8_t>& data) {
  if (data.size() < 0x110) return 0;
  return (static_cast<uint32_t>(data[0x10C]) << 24) |
         (static_cast<uint32_t>(data[0x10D]) << 16) |
         (static_cast<uint32_t>(data[0x10E]) << 8) |
         static_cast<uint32_t>(data[0x10F]);
}

// Determines whether the trailer beyond rom_size is 0xFF/0x00 padding.
bool is_padding_trailer(const std::vector<uint8_t>& data, uint32_t rom_size) {
  bool all_ff = true, all_zero = true;
  for (size_t i = rom_size; i < data.size(); ++i) {
    if (data[i] != 0xFF) all_ff = false;
    if (data[i] != 0x00) all_zero = false;
    if (!all_ff && !all_zero) return false;
  }
  return all_ff || all_zero;
}

}  // namespace

NdsTrimResult trim_nds(const std::string& path, const std::string& output_dir,
                       bool untrim) {
  NdsTrimResult result;
  const fs::path file = from_utf8(path);
  if (!path_exists(file)) {
    result.error = "NDS file not found: " + path;
    return result;
  }

  const auto data = read_file(file);
  if (data.empty()) {
    result.error = "Failed to read NDS file: " + path;
    return result;
  }
  const uint32_t rom_size = nds_rom_size(data);
  if (rom_size == 0) {
    result.error = "Invalid NDS ROM size field in header: " + path;
    return result;
  }

  result.original_size = static_cast<int64_t>(data.size());
  const bool already_trimmed = rom_size < data.size() && is_padding_trailer(data, rom_size);

  const fs::path target_dir =
      output_dir.empty() ? fs::weakly_canonical(file).parent_path()
                         : from_utf8(output_dir);
  fs::create_directories(target_dir);
  const fs::path out = target_dir / file.filename();

  if (untrim) {
    // Restore padding back to the original cart size (field in header).
    if (rom_size == data.size() && !already_trimmed) {
      // Already untrimmed — just copy.
      std::error_code ec;
      fs::copy_file(file, out, fs::copy_options::overwrite_existing, ec);
      if (ec) result.error = "Failed to copy NDS file: " + ec.message();
      result.trimmed_size = result.original_size;
      result.was_trimmed = false;
      result.output_path = to_utf8(out);
      return result;
    }
    std::vector<uint8_t> padded(rom_size, 0xFF);
    std::memcpy(padded.data(), data.data(), data.size());
    if (!write_file(out, padded)) {
      result.error = "Failed to write untrimmed NDS: " + path;
      return result;
    }
    result.trimmed_size = static_cast<int64_t>(rom_size);
    result.was_trimmed = true;
    result.output_path = to_utf8(out);
    return result;
  }

  // Trim: strip trailing padding down to rom_size.
  if (!already_trimmed && rom_size == data.size()) {
    // Nothing to trim — copy unchanged.
    std::error_code ec;
    fs::copy_file(file, out, fs::copy_options::overwrite_existing, ec);
    if (ec) result.error = "Failed to copy NDS file: " + ec.message();
    result.trimmed_size = result.original_size;
    result.was_trimmed = false;
    result.output_path = to_utf8(out);
    return result;
  }
  std::vector<uint8_t> trimmed(data.begin(), data.begin() + rom_size);
  if (!write_file(out, trimmed)) {
    result.error = "Failed to write trimmed NDS: " + path;
    return result;
  }
  result.trimmed_size = static_cast<int64_t>(rom_size);
  result.was_trimmed = true;
  result.output_path = to_utf8(out);
  return result;
}

}  // namespace openrom
