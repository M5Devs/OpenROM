#include "detector.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <regex>
#include <sstream>

#include "common.h"

namespace openrom {
namespace {

const std::map<std::string, std::string> kSupportedInput = {
    {".iso", "ISO"},   {".bin", "BIN"},   {".cue", "CUE"},   {".gdi", "GDI"},
    {".cdi", "CDI"},   {".img", "IMG"},   {".ecm", "ECM"},   {".chd", "CHD"},
    {".cso", "CSO"},   {".ciso", "CISO"}, {".zso", "ZSO"},   {".rvz", "RVZ"},
    {".wia", "WIA"},
    {".wbfs", "WBFS"}, {".wud", "WUD"},   {".wux", "WUX"},   {".wua", "WUA"},
    {".nkit.iso", "NKIT"}, {".gcz", "GCZ"}, {".cci", "CCI"}, {".zar", "ZAR"},
    {".3ds", "3DS"}, {".cxi", "CXC"},   {".cfa", "CFA"},   {".cia", "CIA"},
    {".zcci", "Z3DS"}, {".zcxi", "Z3DS"}, {".zcia", "Z3DS"}, {".z3dsx", "Z3DS"},
    {".bcci", "3DS"}, {".bcxi", "3DS"}, {".bcia", "3DS"},
    {".nds", "NDS"}, {".dsi", "DSI"},   {".nsp", "NSP"},   {".xci", "XCI"},
    {".nsz", "NSZ"}, {".xcz", "XCZ"},   {".pbp", "PBP"},   {".pkg", "PKG"}};

const std::map<std::string, std::string> kPlatformMap = {
    {"ISO", "ISO Image"},       {"BIN", "CD Image"},
    {"CUE", "CD Cue Sheet"},    {"GDI", "Dreamcast GDI"},
    {"CDI", "Dreamcast CDI"},   {"IMG", "Disk Image"},
    {"ECM", "ECM Compressed"},  {"CHD", "CHD Archive"},
    {"CSO", "Compressed ISO"},  {"CISO", "Compressed ISO"},
    {"ZSO", "Compressed ISO"},
    {"XISO", "Xbox ISO"},       {"CCI", "Xbox 360 CCI"},
    {"ZAR", "Xbox 360 ZAR"},    {"RVZ", "GameCube / Wii"},
    {"WIA", "GameCube / Wii"},  {"WBFS", "Wii"},
    {"GCZ", "GameCube / Wii"},  {"WUD", "Wii U"},
    {"WUX", "Wii U"},           {"WUA", "Wii U (ZArchive)"},
    {"NKIT", "GameCube / Wii"}, {"Saturn", "Sega Saturn"},
    {"Sega CD", "Sega CD / Mega-CD"},
    {"PC-Engine CD", "PC-Engine CD / TurboGrafx-CD"},
    {"Neo Geo CD", "Neo Geo CD"},
    {"3DS", "Nintendo 3DS"},    {"CXC", "Nintendo 3DS"},
    {"CFA", "Nintendo 3DS"},    {"CIA", "Nintendo 3DS"},
    {"Z3DS", "Nintendo 3DS"},   {"NDS", "Nintendo DS"},
    {"DSI", "Nintendo DSi"},    {"NSP", "Nintendo Switch"},
    {"XCI", "Nintendo Switch"}, {"NSZ", "Nintendo Switch"},
    {"XCZ", "Nintendo Switch"}, {"WUD", "Wii U"},
    {"WUX", "Wii U"},           {"WUA", "Wii U"},
    {"PBP", "PlayStation"},     {"PKG", "PlayStation"}};

const std::map<std::string, std::string> kFormatColors = {
    {"ISO", "#e94560"},   {"BIN", "#f9a825"},   {"CUE", "#f9a825"},
    {"GDI", "#9c27b0"},   {"CDI", "#7b1fa2"},   {"IMG", "#673ab7"},
    {"CHD", "#00bcd4"},   {"CSO", "#4caf50"},   {"CISO", "#4caf50"},
    {"ZSO", "#4caf50"},
    {"ECM", "#ff9800"},   {"XISO", "#e91e63"},  {"CCI", "#4caf50"},
    {"ZAR", "#388e3c"},   {"RVZ", "#3f51b5"},   {"WIA", "#5c6bc0"},
    {"WBFS", "#7986cb"},  {"GCZ", "#9fa8da"},   {"WUD", "#e65100"},
    {"WUX", "#ef6c00"},   {"WUA", "#e65100"},   {"NKIT", "#1a237e"},
    {"3DS", "#4caf50"},   {"CXC", "#4caf50"},   {"CFA", "#4caf50"},
    {"CIA", "#4caf50"},   {"Z3DS", "#4caf50"},  {"NDS", "#e91e63"},
    {"DSI", "#e91e63"},   {"NSP", "#3f51b5"},   {"XCI", "#3f51b5"},
    {"NSZ", "#3f51b5"},   {"XCZ", "#3f51b5"},   {"PBP", "#7b1fa2"},
    {"PKG", "#7b1fa2"},
    {"UNKNOWN", "#7a8a9a"}, {"Saturn", "#1565c0"}, {"Sega CD", "#4a148c"},
    {"PC-Engine CD", "#bf360c"}, {"Neo Geo CD", "#b71c1c"}};

const std::map<std::string, std::vector<std::string>> kConversionMap = {
    {"ISO", {"CHD", "CSO", "CISO", "ZSO", "ECM", "RVZ"}},
    {"BIN", {"CHD", "ECM"}},
    {"CUE", {"CHD"}},
    {"GDI", {"CHD"}},
    {"CDI", {"CHD"}},
    {"IMG", {"CHD"}},
    {"CHD", {"ISO", "BIN/CUE"}},
    {"CSO", {"ISO"}},
    {"CISO", {"ISO"}},
    {"ZSO", {"ISO"}},
    {"ECM", {"ISO", "BIN"}},
    {"RVZ", {"ISO"}},
    {"WIA", {"ISO"}},
    {"WBFS", {"ISO"}},
    {"GCZ", {"ISO"}},
    // Newer formats are routed to Store .orplug plugins (d3DSe, z3ds-compress,
    // nsz, wudtool, pstools, xbtools) rather than converted by core directly.
    {"3DS", {}},   {"CXC", {}},   {"CFA", {}},   {"CIA", {}},
    {"Z3DS", {}},  {"NDS", {}},   {"DSI", {}},   {"NSP", {}},
    {"XCI", {}},   {"NSZ", {}},   {"XCZ", {}},   {"WUD", {}},
    {"WUX", {}},   {"WUA", {}},   {"PBP", {}},   {"PKG", {}}};

const std::map<std::string, std::string> kCommandTemplates = {
    {"ISO->CHD", "chdman createdvd -i \"{in}\" -o \"{out}\""},
    {"ISO->CSO", "maxcso --block=2048 \"{in}\" -o \"{out}\""},
    {"ISO->CISO", "maxcso --block=2048 \"{in}\" -o \"{out}\""},
    {"CISO->ISO", "maxcso --decompress \"{in}\" -o \"{out}\""},
    {"ISO->ZSO",
     "maxcso --format=zso --block=2048 --use-lz4brute \"{in}\" -o \"{out}\""},
    {"ISO->ECM", "ecm \"{in}\" \"{out}\""},
    {"ISO->RVZ", "nintool convert \"{in}\" \"{out}\""},
    {"BIN->CHD", "chdman createcd -i \"{cue}\" -o \"{out}\""},
    {"BIN->ECM", "ecm \"{in}\" \"{out}\""},
    {"CUE->CHD", "chdman createcd -i \"{in}\" -o \"{out}\""},
    {"GDI->CHD", "chdman createcd -i \"{in}\" -o \"{out}\""},
    {"CDI->CHD", "chdman createcd -i \"{in}\" -o \"{out}\""},
    {"IMG->CHD", "chdman createdvd -i \"{in}\" -o \"{out}\""},
    {"CHD->ISO", "chdman extractdvd -i \"{in}\" -o \"{out}\""},
    {"CHD->BIN/CUE", "chdman extractcd -i \"{in}\" -o \"{out_cue}\""},
    {"CHD->BIN", "chdman extractcd -i \"{in}\" -o \"{out_cue}\""},
    {"CSO->ISO", "maxcso --decompress \"{in}\" -o \"{out}\""},
    {"ZSO->ISO", "maxcso --decompress \"{in}\" -o \"{out}\""},
    {"ECM->ISO", "unecm \"{in}\" \"{out}\""},
    {"ECM->BIN", "unecm \"{in}\" \"{out}\""},
    {"RVZ->ISO", "nintool convert \"{in}\" \"{out}\""},
    {"WIA->ISO", "nintool convert \"{in}\" \"{out}\""},
    {"WBFS->ISO", "nintool convert \"{in}\" \"{out}\""},
    {"GCZ->ISO", "nintool convert \"{in}\" \"{out}\""}};

const std::string kChdMagic = "MComprHD";
const std::string kPs2Magic = "PLAYSTATION";
const std::string kPs1Magic = "PlayStation";
const std::string kPs1MagicUpper = "PLAYSTATION";
const std::string kSaturn1 = "SEGA SEGASATURN";
const std::string kSaturn2 = "SEGA SATURN ";
const std::string kDreamcast = "SEGA SEGAKATANA";
const std::string kSegaCd1 = "SEGADISCSYSTEM";
const std::string kSegaCd2 = "SEGA_CD";
const std::string kPceCd = "PC Engine CD-ROM SYSTEM";
const std::string kNeoGeoCd = "NEO-GEO CD";
const std::string kXbox = "MICROSOFT*XBOX*MEDIA";
constexpr uint32_t kGcMagic = 0xC2339F3D;
constexpr uint32_t kWiiMagic = 0x5D1C9EA3;

// ── Nintendo 3DS / Azahar ────────────────────────────────────────────────
const std::string kNcsdMagic = "NCSD";  // at 0x100 in .cci/.3ds
const std::string kNcchMagic = "NCCH";  // at 0x100 in .cxi/.cfa
const std::string kZ3dsMagic = "Z3DS";  // compressed 3DS (.zcci/.zcxi/.zcia/.z3dsx)
const std::string kBccBundleMagic = "BCC1";  // .bcci/.bcxi/.bcia bundles
const std::string kCiaMagic = "CIA";  // .cia installer (also appears at 0x00)

// ── Nintendo DS ──────────────────────────────────────────────────────────
constexpr uint16_t kNdsRomSizeOffset = 0x10C;  // NDS header ROM size (bytes)
// ".nds" trimmed carts have 0xFF/0x00 padding beyond the actual ROM size.

// ── Nintendo Switch ──────────────────────────────────────────────────────
const std::string kPfs0Magic = "PFS0";  // .nsp at 0x00
const std::string kHeadMagic = "HEAD";  // .xci at 0x100
const std::string kNszMagic = "NSZ0";   // .nsz
const std::string kXczMagic = "XCZ0";   // .xcz

// ── Wii U ────────────────────────────────────────────────────────────────
const std::string kWuxMagic = "WUX0";   // .wux at 0x00
// ".wud" detected by header layout; ".wua" via ZArchive footer magic below.

// ── PlayStation ──────────────────────────────────────────────────────────
const std::string kPbpMagic = "\x00PBP";        // .pbp at 0x00
const std::string kPkgMagic = "\x7F" "CNT";     // .pkg at 0x00

bool contains(const std::vector<uint8_t>& data, const std::string& needle,
              size_t start = 0, size_t end = std::string::npos) {
  if (needle.empty() || data.size() < needle.size()) return false;
  const size_t limit = std::min(end == std::string::npos ? data.size() : end,
                                data.size());
  if (start >= limit || limit - start < needle.size()) return false;
  for (size_t i = start; i + needle.size() <= limit; ++i) {
    bool match = true;
    for (size_t j = 0; j < needle.size(); ++j) {
      if (data[i + j] != static_cast<uint8_t>(needle[j])) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

bool equals_at(const std::vector<uint8_t>& data, size_t offset,
               const std::string& needle) {
  if (offset + needle.size() > data.size()) return false;
  for (size_t i = 0; i < needle.size(); ++i) {
    if (data[offset + i] != static_cast<uint8_t>(needle[i])) return false;
  }
  return true;
}

uint32_t be32(const std::vector<uint8_t>& data, size_t offset) {
  if (offset + 4 > data.size()) return 0;
  return (static_cast<uint32_t>(data[offset]) << 24) |
         (static_cast<uint32_t>(data[offset + 1]) << 16) |
         (static_cast<uint32_t>(data[offset + 2]) << 8) |
         static_cast<uint32_t>(data[offset + 3]);
}

uint32_t le32(const std::vector<uint8_t>& data, size_t offset) {
  if (offset + 4 > data.size()) return 0;
  return static_cast<uint32_t>(data[offset]) |
         (static_cast<uint32_t>(data[offset + 1]) << 8) |
         (static_cast<uint32_t>(data[offset + 2]) << 16) |
         (static_cast<uint32_t>(data[offset + 3]) << 24);
}

std::string replace_all(std::string value, const std::string& from,
                        const std::string& to) {
  size_t position = 0;
  while ((position = value.find(from, position)) != std::string::npos) {
    value.replace(position, from.size(), to);
    position += to.size();
  }
  return value;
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

std::optional<std::string> cue_referenced_image(const std::string& cue_path) {
  try {
    const fs::path cue = from_utf8(cue_path);
    if (!path_exists(cue)) return std::nullopt;
    const auto bytes = read_file(cue);
    std::string content(bytes.begin(), bytes.end());
    if (content.size() >= 3 && static_cast<uint8_t>(content[0]) == 0xEF &&
        static_cast<uint8_t>(content[1]) == 0xBB &&
        static_cast<uint8_t>(content[2]) == 0xBF) {
      content.erase(0, 3);
    }
    const std::regex file_re(
        R"(^\s*FILE\s+(.+?)\s+(BINARY|WAVE|MP3|AIFF|MOTOROLA)\s*$)",
        std::regex::icase);
    const fs::path cue_dir = fs::weakly_canonical(cue).parent_path();
    for (const auto& line : split_lines(content)) {
      std::smatch match;
      const std::string trimmed = trim(line);
      if (!std::regex_match(trimmed, match, file_re)) continue;
      std::string name = trim(match[1].str());
      name = strip_quotes(name);
      if (name.empty()) continue;
      const fs::path resolved = fs::weakly_canonical(cue_dir / from_utf8(name));
      if (path_exists(resolved)) return to_utf8(resolved);
    }
  } catch (...) {
  }
  return std::nullopt;
}

std::optional<std::string> guess_cue_platform(const std::string& cue_path) {
  const auto image = cue_referenced_image(cue_path);
  if (!image) return std::nullopt;
  const auto header = read_prefix(from_utf8(*image), 0x10000);
  if (header.empty()) return std::nullopt;
  if (contains(header, kDreamcast)) return "Dreamcast";
  if (equals_at(header, 0x10, kSaturn1) || equals_at(header, 0x00, kSaturn2)) {
    return "Saturn";
  }
  if (equals_at(header, 0x10, kSegaCd1) || equals_at(header, 0x00, kSegaCd2)) {
    return "Sega CD";
  }
  if (contains(header, kPceCd, 0, 2048)) return "PC-Engine CD";
  if (contains(header, kNeoGeoCd, 0, 0x800)) return "Neo Geo CD";
  if (contains(header, kPs2Magic, 0x8000, 0x8800)) return "PS2";
  if (contains(header, kPs1Magic, 0, 65536) ||
      contains(header, kPs1MagicUpper, 0, 65536)) {
    return "PS1";
  }
  return std::nullopt;
}

}  // namespace

namespace {

std::string guess_ciso_platform(const std::vector<uint8_t>& header) {
  if (header.size() < 20 || !equals_at(header, 0, "CISO")) return "UNKNOWN";
  const uint32_t psp_header_size = le32(header, 4);
  const uint32_t psp_block_size = le32(header, 12);
  const uint8_t psp_version = header[16];
  if (psp_header_size == 0x18 && psp_version == 1 && psp_block_size == 2048) {
    return "PSP / PS2";
  }
  // Wii/GameCube CISO stores the block size directly after the magic; nod's
  // writer uses 2 MiB blocks, while PSP CISO uses 2048-byte blocks.
  const uint32_t wii_block_size = le32(header, 4);
  if (wii_block_size >= 0x8000 && wii_block_size <= 0x1000000) {
    return "GameCube / Wii";
  }
  return "UNKNOWN";
}

namespace {

// ── Nintendo 3DS magic-byte disambiguation ───────────────────────────────
// .cci/.3ds files use NCSD at 0x100; Xbox 360 .cci files do NOT, so we must
// verify the magic before claiming a file is a 3DS image.
bool is_3ds_image(const std::vector<uint8_t>& header) {
  return equals_at(header, 0x100, kNcsdMagic);
}

bool is_cxi_image(const std::vector<uint8_t>& header) {
  return equals_at(header, 0x100, kNcchMagic);
}

bool is_z3ds(const std::vector<uint8_t>& header) {
  return contains(header, kZ3dsMagic, 0, 64);
}

bool is_bcc_bundle(const std::vector<uint8_t>& header) {
  return equals_at(header, 0, kBccBundleMagic);
}

// ── Nintendo DS trimmed-cart detection ───────────────────────────────────
// Reads the ROM-size field at 0x10C from the NDS/DSi header and reports
// whether the file contains trailing 0xFF/0x00 padding (i.e. is trimmed).
std::string nds_trim_state(const std::vector<uint8_t>& data) {
  if (data.size() < kNdsRomSizeOffset + 4) return "UNKNOWN";
  const uint32_t rom_size = le32(data, kNdsRomSizeOffset);
  if (rom_size == 0 || rom_size > data.size()) return "UNKNOWN";
  if (rom_size == data.size()) return "untrimmed";
  // Verify the trailer beyond rom_size is padding (0xFF or 0x00).
  bool all_ff = true, all_zero = true;
  for (size_t i = rom_size; i < data.size(); ++i) {
    if (data[i] != 0xFF) all_ff = false;
    if (data[i] != 0x00) all_zero = false;
    if (!all_ff && !all_zero) break;
  }
  return (all_ff || all_zero) ? "trimmed" : "untrimmed";
}

}  // namespace

std::string guess_platform(const std::string& filepath, const std::string& fmt,
                           int64_t size, const std::vector<uint8_t>& header) {
  if (fmt == "ZAR") return "Xbox 360";
  if (fmt == "GDI") return "Dreamcast";
  if (fmt == "CDI") return "Dreamcast";
  if (fmt == "CSO" || fmt == "ZSO") {
    return size < 2LL * 1024 * 1024 * 1024 ? "PSP" : "PSP / PS2";
  }
  if (fmt == "CISO") return guess_ciso_platform(header);
  if (fmt == "XISO") return "Xbox";
  if (fmt == "CUE") {
    const auto platform = guess_cue_platform(filepath);
    return platform ? *platform : "UNKNOWN";
  }

  // ── 3DS / Azahar (disambiguate .cci from Xbox 360 .cci) ────────────────
  if (fmt == "CCI") {
    return is_3ds_image(header) ? "3DS" : "Xbox 360";
  }
  if (fmt == "3DS") return is_3ds_image(header) ? "3DS" : "UNKNOWN";
  if (fmt == "CXC") return is_cxi_image(header) ? "3DS (CXC)" : "UNKNOWN";
  if (fmt == "CFA") return is_cxi_image(header) ? "3DS (CFA)" : "UNKNOWN";
  if (fmt == "CIA") {
    // .cia installer: CIA magic at 0x00 or at offset 8 (CIA wrapper).
    if (equals_at(header, 0, kCiaMagic) || equals_at(header, 8, kCiaMagic)) {
      return "3DS (CIA)";
    }
    return "UNKNOWN";
  }
  if (fmt == "Z3DS") return is_z3ds(header) ? "3DS (Z3DS)" : "UNKNOWN";
  if (fmt == "NDS" || fmt == "DSI") return "Nintendo DS";
  if (fmt == "NSP") return equals_at(header, 0, kPfs0Magic) ? "Nintendo Switch" : "UNKNOWN";
  if (fmt == "XCI") return equals_at(header, 0x100, kHeadMagic) ? "Nintendo Switch" : "UNKNOWN";
  if (fmt == "NSZ") return equals_at(header, 0, kNszMagic) ? "Nintendo Switch (NSZ)" : "UNKNOWN";
  if (fmt == "XCZ") return equals_at(header, 0, kXczMagic) ? "Nintendo Switch (XCZ)" : "UNKNOWN";
  if (fmt == "WUD") return "Wii U";
  if (fmt == "WUX") return equals_at(header, 0, kWuxMagic) ? "Wii U" : "UNKNOWN";
  if (fmt == "WUA") return "Wii U (ZArchive)";
  if (fmt == "PBP") return equals_at(header, 0, kPbpMagic) ? "PlayStation (PSP/PS1/PS3 PBP)" : "UNKNOWN";
  if (fmt == "PKG") return equals_at(header, 0, kPkgMagic) ? "PlayStation (PKG)" : "UNKNOWN";

  if (fmt == "ISO" || fmt == "BIN" || fmt == "IMG") {
    if (fmt == "ISO" || fmt == "IMG") {
      if (equals_at(header, 0x10000, kXbox)) return "Xbox";
      try {
        std::ifstream in(from_utf8(filepath), std::ios::binary);
        if (in) {
          in.seekg(0x2090000);
          std::vector<uint8_t> tail(kXbox.size());
          in.read(reinterpret_cast<char*>(tail.data()),
                  static_cast<std::streamsize>(tail.size()));
          if (static_cast<size_t>(in.gcount()) == tail.size() &&
              equals_at(tail, 0, kXbox)) {
            return "Xbox";
          }
        }
      } catch (...) {
      }
      if (contains(header, "PSP_GAME", 0, 65536) ||
          contains(header, "UMD_DATA", 0, 65536)) {
        return "PSP";
      }
      // PS3 ISO disc header (SCE header at 0x100)
      if (header.size() >= 0x108 && equals_at(header, 0x100, "SCE")) {
        return "PlayStation 3";
      }
      if (header.size() >= 0x20 && be32(header, 0x1C) == kGcMagic) {
        return "GameCube";
      }
      if (header.size() >= 0x1C && be32(header, 0x18) == kWiiMagic) {
        return "Wii";
      }
    }
    if (equals_at(header, 0x10, kSaturn1) || equals_at(header, 0x00, kSaturn2)) {
      return "Saturn";
    }
    if (equals_at(header, 0x10, kSegaCd1) || equals_at(header, 0x00, kSegaCd2)) {
      return "Sega CD";
    }
    if (contains(header, kPceCd, 0, 2048)) return "PC-Engine CD";
    if (contains(header, kNeoGeoCd, 0, 0x800)) return "Neo Geo CD";
    if (contains(header, kPs2Magic, 0x8000, 0x8800)) return "PS2";
    if (contains(header, kPs1Magic, 0, 65536) ||
        contains(header, kPs1MagicUpper, 0, 65536)) {
      return "PS1";
    }
    return "UNKNOWN";
  }

  const auto it = platform_map().find(fmt);
  return it != platform_map().end() ? it->second : "ROM File";
}

std::string chd_type_by_size(int64_t size) {
  return (static_cast<double>(size) / (1024.0 * 1024.0)) < 900.0 ? "cd" : "dvd";
}

std::string read_chd_type(const std::string& filepath) {
  try {
    const fs::path path = from_utf8(filepath);
    const auto raw = read_prefix(path, 128);
    const auto size = static_cast<int64_t>(path_size(path));
    if (raw.size() < 16 || !equals_at(raw, 0, kChdMagic)) {
      return chd_type_by_size(size);
    }
    const uint32_t version = be32(raw, 12);
    if (version == 5 && raw.size() >= 64) {
      const uint32_t unit_bytes = be32(raw, 60);
      if (unit_bytes == 2448) return "cd";
      if (unit_bytes == 512 || unit_bytes == 2048 || unit_bytes == 4096) {
        return "dvd";
      }
    } else if (version == 4 && raw.size() >= 108) {
      const uint32_t flags = be32(raw, 16);
      return (flags & 0x2) != 0 ? "cd" : "dvd";
    }
    return chd_type_by_size(size);
  } catch (...) {
    return "cd";
  }
}

std::optional<std::string> find_pair(const std::string& filepath,
                                     const std::string& target_ext) {
  const auto dot = filepath.find_last_of('.');
  const std::string base = dot == std::string::npos ? filepath : filepath.substr(0, dot);
  const std::string candidate =
      base + (target_ext.front() == '.' ? target_ext : "." + target_ext);
  if (path_exists(from_utf8(candidate))) return candidate;
  return std::nullopt;
}

}  // namespace

const std::map<std::string, std::string>& supported_input() { return kSupportedInput; }
const std::map<std::string, std::string>& platform_map() { return kPlatformMap; }
const std::map<std::string, std::string>& format_colors() { return kFormatColors; }
const std::map<std::string, std::vector<std::string>>& conversion_map() {
  return kConversionMap;
}
const std::map<std::string, std::string>& command_templates() {
  return kCommandTemplates;
}

std::string get_extension(const std::string& filename) {
  const std::string lower = lower_ascii(filename);
  std::vector<std::string> keys;
  keys.reserve(kSupportedInput.size());
  for (const auto& entry : kSupportedInput) keys.push_back(entry.first);
  std::sort(keys.begin(), keys.end(),
            [](const std::string& a, const std::string& b) {
              return a.size() > b.size();
            });
  for (const auto& key : keys) {
    if (ends_with_icase(lower, key)) {
      return key.front() == '.' ? key.substr(1) : key;
    }
  }
  const auto dot = lower.find_last_of('.');
  return dot == std::string::npos ? "" : lower.substr(dot + 1);
}

std::string get_output_name(const std::string& input, const std::string& new_ext) {
  const std::string clean_ext = new_ext.empty()
                                    ? ""
                                    : (new_ext.front() == '.' ? new_ext.substr(1)
                                                              : new_ext);
  const std::string current_ext = get_extension(input);
  const std::string ext_with_dot = "." + current_ext;
  std::string base;
  if (ends_with_icase(input, ext_with_dot)) {
    base = input.substr(0, input.size() - ext_with_dot.size());
  } else {
    const auto dot = input.find_last_of('.');
    base = dot == std::string::npos ? input : input.substr(0, dot);
  }
  if (ends_with_icase(base, "." + lower_ascii(clean_ext))) return base;
  return base + "." + clean_ext;
}

std::string get_badge_color(const std::string& fmt) {
  const auto it = kFormatColors.find(upper_ascii(fmt));
  return it != kFormatColors.end() ? it->second : kFormatColors.at("UNKNOWN");
}

std::vector<std::string> get_valid_targets(const std::string& fmt) {
  const auto it = kConversionMap.find(upper_ascii(fmt));
  return it != kConversionMap.end() ? it->second : std::vector<std::string>{};
}

std::string get_command_preview(const std::string& fmt, const std::string& target,
                                const std::string& filename) {
  const std::string key = upper_ascii(fmt) + "->" + upper_ascii(target);
  const auto it = kCommandTemplates.find(key);
  if (it == kCommandTemplates.end()) return fmt + " -> " + target;
  std::string target_ext = lower_ascii(target);
  target_ext = replace_all(target_ext, "/cue", "");
  const std::string out_name = get_output_name(filename, target_ext);
  const auto dot = filename.find_last_of('.');
  const std::string base = dot == std::string::npos ? filename : filename.substr(0, dot);
  const std::string cue_name = base + ".cue";
  std::string result = it->second;
  result = replace_all(result, "{in}", filename);
  result = replace_all(result, "{out}", out_name);
  result = replace_all(result, "{cue}", cue_name);
  result = replace_all(result, "{out_cue}", cue_name);
  return result;
}

bool detect_file(const std::string& path, FileInfo& out, std::string& error) {
  const fs::path file_path = from_utf8(path);
  if (!path_exists(file_path)) {
    error = "File not found: " + path;
    return false;
  }
  const std::string name = basename(file_path);
  const std::string raw_ext = get_extension(name);
  const std::string ext =
      raw_ext.empty() ? "" : (raw_ext.front() == '.' ? raw_ext : "." + raw_ext);
  const auto supported = kSupportedInput.find(ext);
  const std::string fmt =
      supported != kSupportedInput.end() ? supported->second : "UNKNOWN";
  const int64_t size = static_cast<int64_t>(path_size(file_path));
  const auto header = read_prefix(file_path, 0x210000);

  out = FileInfo{};
  out.filepath = path;
  out.filename = name;
  out.format = fmt;
  out.platform = guess_platform(path, fmt, size, header);
  out.size_bytes = size;
  out.size_str = human_bytes(size);
  out.needs_ecm_decode = (fmt == "ECM");
  out.valid_targets = get_valid_targets(fmt);
  out.badge_color = get_badge_color(fmt);
  if (fmt == "CHD") out.chd_type = read_chd_type(path);
  if (fmt == "BIN") out.paired_cue = find_pair(path, ".cue");
  if (fmt == "CUE") out.paired_bin = find_pair(path, ".bin");
  return true;
}

std::vector<FileInfo> detect_folder(const std::string& folder, std::string& error) {
  std::vector<FileInfo> results;
  std::error_code ec;
  const fs::path dir = from_utf8(folder);
  if (!fs::is_directory(dir, ec)) {
    error = "Directory not found: " + folder;
    return results;
  }
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (ec) break;
    if (!entry.is_regular_file()) continue;
    const std::string name = basename(entry.path());
    const std::string raw_ext = get_extension(name);
    const std::string ext =
        raw_ext.empty() ? "" : (raw_ext.front() == '.' ? raw_ext : "." + raw_ext);
    if (kSupportedInput.find(ext) == kSupportedInput.end()) continue;
    FileInfo info;
    std::string file_error;
    if (detect_file(to_utf8(entry.path()), info, file_error)) {
      info.filepath = to_utf8(entry.path());
      info.filename = name;
      results.push_back(info);
    }
  }
  return results;
}

std::string file_info_json(const FileInfo& info) {
  std::ostringstream os;
  os << "{";
  os << "\"format\":" << json_string(info.format) << ",";
  os << "\"platform\":" << json_string(info.platform) << ",";
  os << "\"size_bytes\":" << info.size_bytes << ",";
  os << "\"size_str\":" << json_string(info.size_str) << ",";
  os << "\"needs_ecm_decode\":" << json_bool(info.needs_ecm_decode) << ",";
  os << "\"paired_cue\":" << json_optional_string(info.paired_cue) << ",";
  os << "\"paired_bin\":" << json_optional_string(info.paired_bin) << ",";
  os << "\"chd_type\":" << json_optional_string(info.chd_type) << ",";
  os << "\"valid_targets\":[";
  for (size_t i = 0; i < info.valid_targets.size(); ++i) {
    if (i) os << ",";
    os << json_string(info.valid_targets[i]);
  }
  os << "],";
  os << "\"badge_color\":" << json_string(info.badge_color);
  if (info.filepath) os << ",\"filepath\":" << json_string(*info.filepath);
  if (info.filename) os << ",\"filename\":" << json_string(*info.filename);
  os << "}";
  return os.str();
}

std::string detect_file_json(const std::string& path) {
  FileInfo info;
  std::string error;
  if (!detect_file(path, info, error)) {
    return "{\"error\":" + json_string(error) + "}";
  }
  return file_info_json(info);
}

std::string detect_folder_json(const std::string& folder) {
  std::string error;
  const auto results = detect_folder(folder, error);
  if (!error.empty()) {
    return "{\"error\":" + json_string(error) + "}";
  }
  std::ostringstream os;
  os << "[";
  for (size_t i = 0; i < results.size(); ++i) {
    if (i) os << ",";
    os << file_info_json(results[i]);
  }
  os << "]";
  return os.str();
}

}  // namespace openrom
