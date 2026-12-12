#include "catch.hpp"

#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "common.h"
#include "detector.h"
#include "test_util.h"

using namespace openrom;

TEST_CASE("get_extension resolves the longest known suffix") {
  CHECK(get_extension("tom_jerry.bin.ecm") == "ecm");
  CHECK(get_extension("game.iso") == "iso");
  CHECK(get_extension("disc.cue") == "cue");
  CHECK(get_extension("archive.tar.gz") == "gz");
  CHECK(get_extension("game.nkit.iso") == "nkit.iso");
}

TEST_CASE("get_output_name matches the Dart implementation") {
  CHECK(get_output_name("tom_jerry.bin.ecm", "bin") == "tom_jerry.bin");
  CHECK(get_output_name("tom_jerry.bin.ecm", ".bin") == "tom_jerry.bin");
  CHECK(get_output_name("game.iso", "chd") == "game.chd");
  CHECK(get_output_name("disc.bin", "ecm") == "disc.ecm");
}

TEST_CASE("detect_file format and target matrix") {
  testutil::TempDir tmp("detector_matrix");
  struct Case {
    const char* name;
    const char* format;
    std::vector<std::string> targets;
  };
  const std::vector<Case> cases = {
      {"tom_jerry.bin.ecm", "ECM", {"ISO", "BIN"}},
      {"game.iso", "ISO", {"CHD", "CSO", "CISO", "ZSO", "ECM", "RVZ"}},
      {"disc.bin", "BIN", {"CHD", "ECM"}},
      {"disc.cue", "CUE", {"CHD"}},
      {"sonic.gdi", "GDI", {"CHD"}},
      {"halo.chd", "CHD", {"ISO", "BIN/CUE"}},
      {"psp_game.cso", "CSO", {"ISO"}},
      {"psp_game.zso", "ZSO", {"ISO"}},
      {"psp_game.ciso", "CISO", {"ISO"}},
      {"wii_game.ciso", "CISO", {"ISO"}},
      {"game360.cci", "CCI", {}},
      {"game360.zar", "ZAR", {}},
  };

  for (const auto& item : cases) {
    const auto path = tmp.path / item.name;
    testutil::write_bytes(path, std::vector<uint8_t>(1024, 0));
    FileInfo info;
    std::string error;
    INFO(item.name);
    REQUIRE(detect_file(to_utf8(path), info, error));
    CHECK(info.format == item.format);
    CHECK(info.valid_targets == item.targets);
  }
}

TEST_CASE("CISO magic distinguishes Wii from PSP/PS2") {
  testutil::TempDir tmp("detector_ciso_platforms");

  auto psp = tmp.path / "psp_game.ciso";
  std::vector<uint8_t> psp_data(2048, 0);
  std::memcpy(psp_data.data(), "CISO", 4);
  const uint32_t psp_header = 0x18;
  const uint32_t psp_block = 2048;
  std::memcpy(psp_data.data() + 4, &psp_header, 4);
  std::memcpy(psp_data.data() + 12, &psp_block, 4);
  psp_data[16] = 1;
  testutil::write_bytes(psp, psp_data);
  FileInfo psp_info;
  std::string error;
  REQUIRE(detect_file(to_utf8(psp), psp_info, error));
  CHECK(psp_info.format == "CISO");
  CHECK(psp_info.platform == "PSP / PS2");
  CHECK(psp_info.valid_targets == std::vector<std::string>{"ISO"});

  auto wii = tmp.path / "wii_game.ciso";
  std::vector<uint8_t> wii_data(2048, 0);
  std::memcpy(wii_data.data(), "CISO", 4);
  const uint32_t wii_block = 0x200000;
  std::memcpy(wii_data.data() + 4, &wii_block, 4);
  testutil::write_bytes(wii, wii_data);
  FileInfo wii_info;
  REQUIRE(detect_file(to_utf8(wii), wii_info, error));
  CHECK(wii_info.format == "CISO");
  CHECK(wii_info.platform == "GameCube / Wii");
  CHECK(wii_info.valid_targets == std::vector<std::string>{"ISO"});
}

TEST_CASE("WUA and unknown ISO platform detection") {
  testutil::TempDir tmp("detector_platforms");
  const auto wua = tmp.path / "game.wua";
  testutil::write_bytes(wua, std::vector<uint8_t>(100, 0));
  FileInfo wua_info;
  std::string error;
  REQUIRE(detect_file(to_utf8(wua), wua_info, error));
  CHECK(wua_info.format == "WUA");
  CHECK(wua_info.platform == "Wii U (ZArchive)");
  CHECK(wua_info.valid_targets.empty());

  const auto iso = tmp.path / "unidentified.iso";
  testutil::write_bytes(iso, std::vector<uint8_t>(2048, 0));
  FileInfo iso_info;
  REQUIRE(detect_file(to_utf8(iso), iso_info, error));
  CHECK(iso_info.format == "ISO");
  CHECK(iso_info.platform == "UNKNOWN");
}

TEST_CASE("Xbox magic detection at the fast and slow offsets") {
  testutil::TempDir tmp("detector_xbox");
  const std::string magic = "MICROSOFT*XBOX*MEDIA";

  const auto fast = tmp.path / "xbox_fast.iso";
  std::vector<uint8_t> fast_data(0x10000 + magic.size() + 1024, 0);
  std::memcpy(fast_data.data() + 0x10000, magic.data(), magic.size());
  testutil::write_bytes(fast, fast_data);
  FileInfo fast_info;
  std::string error;
  REQUIRE(detect_file(to_utf8(fast), fast_info, error));
  CHECK(fast_info.platform == "Xbox");

  const auto slow = tmp.path / "xbox_slow.iso";
  {
    std::ofstream out(slow, std::ios::binary | std::ios::trunc);
    out.seekp(0x2090000);
    out.write(magic.data(), static_cast<std::streamsize>(magic.size()));
  }
  FileInfo slow_info;
  REQUIRE(detect_file(to_utf8(slow), slow_info, error));
  CHECK(slow_info.platform == "Xbox");
}

TEST_CASE("CHD v5 unit size determines cd versus dvd") {
  testutil::TempDir tmp("detector_chd");
  const auto make_chd = [&](const std::string& name, uint32_t unit_bytes) {
    std::vector<uint8_t> data(128, 0);
    std::memcpy(data.data(), "MComprHD", 8);
    testutil::put_be32(data, 12, 5);
    testutil::put_be32(data, 60, unit_bytes);
    const auto path = tmp.path / name;
    testutil::write_bytes(path, data);
    return path;
  };

  FileInfo cd_info;
  std::string error;
  REQUIRE(detect_file(to_utf8(make_chd("cd.chd", 2448)), cd_info, error));
  CHECK(cd_info.chd_type.has_value());
  CHECK(*cd_info.chd_type == "cd");

  FileInfo dvd_info;
  REQUIRE(detect_file(to_utf8(make_chd("dvd.chd", 2048)), dvd_info, error));
  CHECK(dvd_info.chd_type.has_value());
  CHECK(*dvd_info.chd_type == "dvd");
}

TEST_CASE("CUE sheets resolve the platform from the referenced BIN") {
  testutil::TempDir tmp("detector_cue");
  const auto make_disc = [](const std::string& magic, size_t offset) {
    std::vector<uint8_t> data(2352 * 40, 0);
    std::memcpy(data.data() + offset, magic.data(), magic.size());
    return data;
  };
  const std::string cue_body =
      "FILE \"game.bin\" BINARY\n"
      "  TRACK 01 MODE1/2352\n"
      "    INDEX 01 00:00:00\n";

  const auto check_cue = [&](const std::string& name,
                             const std::vector<uint8_t>& image,
                             const std::string& expected) {
    const auto bin = tmp.path / (name + ".bin");
    const auto cue = tmp.path / (name + ".cue");
    testutil::write_bytes(bin, image);
    testutil::write_text(cue, "FILE \"" + bin.filename().string() +
                                  "\" BINARY\n  TRACK 01 MODE1/2352\n"
                                  "    INDEX 01 00:00:00\n");
    FileInfo info;
    std::string error;
    REQUIRE(detect_file(to_utf8(cue), info, error));
    CHECK(info.format == "CUE");
    CHECK(info.platform == expected);
  };

  check_cue("ps1", make_disc("PLAYSTATION", 0x1100), "PS1");
  check_cue("dreamcast", make_disc("SEGA SEGAKATANA", 0x1100), "Dreamcast");
  check_cue("saturn", make_disc("SEGA SEGASATURN", 0x10), "Saturn");

  const auto missing = tmp.path / "missing.cue";
  testutil::write_text(missing, cue_body);
  FileInfo missing_info;
  std::string error;
  REQUIRE(detect_file(to_utf8(missing), missing_info, error));
  CHECK(missing_info.format == "CUE");
  CHECK(missing_info.platform == "UNKNOWN");
}

TEST_CASE("human bytes and conversion helpers") {
  CHECK(human_bytes(0) == "0.0 B");
  CHECK(human_bytes(1536) == "1.5 KB");
  CHECK(human_bytes(5 * 1024 * 1024) == "5.0 MB");
  CHECK(human_bytes(3LL * 1024 * 1024 * 1024) == "3.0 GB");
  CHECK(human_bytes(-1536) == "-1.5 KB");
  CHECK(get_badge_color("iso") == "#e94560");
  CHECK(get_badge_color("unknown") == "#7a8a9a");
  CHECK(get_valid_targets("chd") ==
        std::vector<std::string>({"ISO", "BIN/CUE"}));
}

TEST_CASE("3DS .cci is disambiguated from Xbox 360 .cci via NCSD at 0x100") {
  testutil::TempDir tmp("detector_3ds_vs_xbox360");

  // 3DS .cci with NCSD magic at 0x100.
  std::vector<uint8_t> c3ds(0x200, 0);
  std::memcpy(c3ds.data() + 0x100, "NCSD", 4);
  const auto path3ds = tmp.path / "game.cci";
  testutil::write_bytes(path3ds, c3ds);
  FileInfo info3ds;
  std::string error;
  REQUIRE(detect_file(to_utf8(path3ds), info3ds, error));
  CHECK(info3ds.format == "CCI");
  CHECK(info3ds.platform == "3DS");

  // Xbox 360 .cci without NCSD magic.
  std::vector<uint8_t> c360(0x200, 0);
  const auto path360 = tmp.path / "game360.cci";
  testutil::write_bytes(path360, c360);
  FileInfo info360;
  REQUIRE(detect_file(to_utf8(path360), info360, error));
  CHECK(info360.format == "CCI");
  CHECK(info360.platform == "Xbox 360");
}

TEST_CASE("3DS .cxi detected via NCCH at 0x100") {
  testutil::TempDir tmp("detector_cxi");
  std::vector<uint8_t> cxi(0x200, 0);
  std::memcpy(cxi.data() + 0x100, "NCCH", 4);
  const auto path = tmp.path / "boot.cxi";
  testutil::write_bytes(path, cxi);
  FileInfo info;
  std::string error;
  REQUIRE(detect_file(to_utf8(path), info, error));
  CHECK(info.format == "CXC");
  CHECK(info.platform == "3DS (CXC)");
}

TEST_CASE("Nintendo Switch .nsp detected via PFS0 at 0x00") {
  testutil::TempDir tmp("detector_nsp");
  std::vector<uint8_t> nsp(0x100, 0);
  std::memcpy(nsp.data(), "PFS0", 4);
  const auto path = tmp.path / "game.nsp";
  testutil::write_bytes(path, nsp);
  FileInfo info;
  std::string error;
  REQUIRE(detect_file(to_utf8(path), info, error));
  CHECK(info.format == "NSP");
  CHECK(info.platform == "Nintendo Switch");
}

TEST_CASE("Nintendo Switch .xci detected via HEAD at 0x100") {
  testutil::TempDir tmp("detector_xci");
  std::vector<uint8_t> xci(0x200, 0);
  std::memcpy(xci.data() + 0x100, "HEAD", 4);
  const auto path = tmp.path / "game.xci";
  testutil::write_bytes(path, xci);
  FileInfo info;
  std::string error;
  REQUIRE(detect_file(to_utf8(path), info, error));
  CHECK(info.format == "XCI");
  CHECK(info.platform == "Nintendo Switch");
}

TEST_CASE("PlayStation .pkg detected via \\x7FCNT at 0x00") {
  testutil::TempDir tmp("detector_pkg");
  std::vector<uint8_t> pkg(0x100, 0);
  pkg[0] = 0x7F;
  std::memcpy(pkg.data() + 1, "CNT", 3);
  const auto path = tmp.path / "game.pkg";
  testutil::write_bytes(path, pkg);
  FileInfo info;
  std::string error;
  REQUIRE(detect_file(to_utf8(path), info, error));
  CHECK(info.format == "PKG");
  CHECK(info.platform == "PlayStation (PKG)");
}

TEST_CASE("PlayStation .pbp detected via \\x00PBP at 0x00") {
  testutil::TempDir tmp("detector_pbp");
  std::vector<uint8_t> pbp(0x100, 0);
  std::memcpy(pbp.data(), "\x00PBP", 4);
  const auto path = tmp.path / "eboot.pbp";
  testutil::write_bytes(path, pbp);
  FileInfo info;
  std::string error;
  REQUIRE(detect_file(to_utf8(path), info, error));
  CHECK(info.format == "PBP");
  CHECK(info.platform == "PlayStation (PSP/PS1/PS3 PBP)");
}

TEST_CASE("PS3 ISO detected via SCE header at 0x100") {
  testutil::TempDir tmp("detector_ps3");
  std::vector<uint8_t> iso(0x200, 0);
  std::memcpy(iso.data() + 0x100, "SCE", 3);
  const auto path = tmp.path / "game.iso";
  testutil::write_bytes(path, iso);
  FileInfo info;
  std::string error;
  REQUIRE(detect_file(to_utf8(path), info, error));
  CHECK(info.format == "ISO");
  CHECK(info.platform == "PlayStation 3");
}

TEST_CASE("Newer formats route to Store .orplug plugins (no core targets)") {
  testutil::TempDir tmp("detector_routing");
  const std::vector<std::string> plugin_routed = {"3ds", "nds", "nsp", "xci",
                                                   "nsz", "xcz", "wud", "pbp",
                                                   "pkg"};
  for (const auto& ext : plugin_routed) {
    const auto path = tmp.path / ("game." + ext);
    testutil::write_bytes(path, std::vector<uint8_t>(1024, 0));
    FileInfo info;
    std::string error;
    INFO(ext);
    REQUIRE(detect_file(to_utf8(path), info, error));
    CHECK(info.valid_targets.empty());
  }
}
