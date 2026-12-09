#include "common.h"
#include "catch.hpp"

#include <cstdio>
#include <set>
#include <string>
#include <vector>

#include "hash.h"
#include "mame_auditor.h"
#include "test_util.h"
#include "zip.h"

namespace {

using testutil::TempDir;
using testutil::write_text;

std::string crc_hex(const std::vector<uint8_t>& data) {
  openrom::Crc32 crc;
  crc.update(data.data(), data.size());
  char buffer[9]{};
  std::snprintf(buffer, sizeof(buffer), "%08x", crc.final());
  return buffer;
}

std::string dat_xml() {
  const std::vector<uint8_t> p1 = {1, 2, 3, 4};
  const std::vector<uint8_t> bios = {9, 9};
  const std::string p1_crc = crc_hex(p1);
  const std::string bios_crc = crc_hex(bios);
  std::string xml = "<?xml version=\"1.0\"?>\n<datafile>\n";
  xml += "  <header>\n    <name>MAME Test</name>\n";
  xml += "    <description>MAME Test DAT</description>\n";
  xml += "    <version>0.999</version>\n  </header>\n";
  xml += "  <machine name=\"mslug\" romof=\"neogeo\">\n";
  xml += "    <description>Metal Slug</description>\n";
  xml += "    <rom name=\"201-p1.p1\" size=\"4\" crc=\"" + p1_crc +
         "\" sha1=\"abc\"/>\n  </machine>\n";
  xml += "  <machine name=\"mslug2\">\n";
  xml += "    <description>Metal Slug 2</description>\n";
  xml += "    <rom name=\"201-p1.p1\" size=\"4\" crc=\"" + p1_crc +
         "\" sha1=\"abc\"/>\n  </machine>\n";
  xml += "  <machine name=\"neogeo\" isbios=\"yes\">\n";
  xml += "    <description>Neo-Geo BIOS</description>\n";
  xml += "    <rom name=\"sp-s2.sp1\" size=\"2\" crc=\"" + bios_crc +
         "\" sha1=\"def\"/>\n  </machine>\n";
  xml += "  <machine name=\"kof98\" cloneof=\"kof98n\" romof=\"kof98n\">\n";
  xml += "    <description>King of Fighters 98</description>\n";
  xml += "    <rom name=\"kof98.bin\" size=\"4\" crc=\"" + p1_crc +
         "\" merge=\"kof98n.bin\"/>\n  </machine>\n";
  xml += "  <machine name=\"cave\" romof=\"neogeo\">\n";
  xml += "    <description>Cave Game</description>\n";
  xml += "    <rom name=\"cave.bin\" size=\"4\" crc=\"" + p1_crc +
         "\" sha1=\"abc\"/>\n";
  xml += "    <disk name=\"disk1\" sha1=\"\"/>\n  </machine>\n";
  xml += "</datafile>\n";
  return xml;
}

void make_zip(const openrom::fs::path& path,
              const std::vector<openrom::ZipEntry>& entries) {
  std::string error;
  REQUIRE(openrom::zip_create(openrom::to_utf8(path), entries, error));
}

openrom::ZipEntry entry(const std::string& name, std::vector<uint8_t> data) {
  openrom::ZipEntry value;
  value.name = name;
  value.data = std::move(data);
  return value;
}

openrom::MameAuditReport audit(const std::string& dat,
                               const std::string& folder,
                               openrom::MameAuditOptions options = {}) {
  openrom::MameAuditReport report;
  std::string error;
  REQUIRE(openrom::audit_mame_collection(dat, folder, options, report, error));
  REQUIRE(error.empty());
  return report;
}

const openrom::MameAuditResult* find(const openrom::MameAuditReport& report,
                                     const std::string& name) {
  for (const auto& result : report.results) {
    if (result.name == name) return &result;
  }
  return nullptr;
}

}  // namespace

TEST_CASE("MAME DAT parser reads header and machines", "[mame]") {
  TempDir dir("openrom_mame_parse");
  const auto dat = dir.path / "mame.xml";
  write_text(dat, dat_xml());
  openrom::MameDat parsed;
  std::string error;
  REQUIRE(openrom::parse_mame_dat(openrom::to_utf8(dat), parsed, error));
  REQUIRE(parsed.name == "MAME Test");
  REQUIRE(parsed.description == "MAME Test DAT");
  REQUIRE(parsed.version == "0.999");
  REQUIRE(parsed.machines.size() == 5);
  REQUIRE(parsed.find("mslug") != nullptr);
  REQUIRE(parsed.find("mslug")->description == "Metal Slug");
  REQUIRE(parsed.find("neogeo")->is_bios);
  REQUIRE(parsed.find("kof98")->is_clone());
  REQUIRE(parsed.find("cave")->disks.size() == 1);
}

TEST_CASE("MAME auditor reports complete, BIOS, parent, missing set and CHD",
          "[mame]") {
  TempDir dir("openrom_mame_audit");
  const auto dat = dir.path / "mame.xml";
  write_text(dat, dat_xml());

  make_zip(dir.path / "mslug.zip",
           {entry("201-p1.p1", {1, 2, 3, 4})});
  make_zip(dir.path / "mslug2.zip",
           {entry("201-p1.p1", {1, 2, 3, 4})});
  make_zip(dir.path / "neogeo.zip", {entry("sp-s2.sp1", {9, 9})});
  make_zip(dir.path / "kof98.zip", {entry("other.bin", {1})});

  auto report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path));
  REQUIRE(report.total() == 4);  // BIOS is skipped by default
  REQUIRE(report.skipped_devices == 1);
  REQUIRE(find(report, "mslug")->status == openrom::MameAuditStatus::Complete);
  REQUIRE(find(report, "mslug2")->status == openrom::MameAuditStatus::Complete);
  REQUIRE(find(report, "kof98")->status ==
          openrom::MameAuditStatus::MissingParent);
  REQUIRE(find(report, "cave")->status ==
          openrom::MameAuditStatus::Missing);
}

TEST_CASE("MAME auditor detects missing BIOS and missing set", "[mame]") {
  TempDir dir("openrom_mame_missing");
  const auto dat = dir.path / "mame.xml";
  write_text(dat, dat_xml());
  make_zip(dir.path / "mslug.zip", {entry("201-p1.p1", {1, 2, 3, 4})});

  auto report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path));
  REQUIRE(find(report, "mslug")->status ==
          openrom::MameAuditStatus::MissingBios);
  REQUIRE(find(report, "mslug2")->status ==
          openrom::MameAuditStatus::Missing);
}

TEST_CASE("MAME auditor checks CHD presence and reports JSON shape", "[mame]") {
  TempDir dir("openrom_mame_chd");
  const auto dat = dir.path / "mame.xml";
  write_text(dat, dat_xml());
  make_zip(dir.path / "cave.zip", {entry("cave.bin", {1, 2, 3, 4})});
  make_zip(dir.path / "neogeo.zip", {entry("sp-s2.sp1", {9, 9})});
  auto report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path));
  REQUIRE(find(report, "cave")->status ==
          openrom::MameAuditStatus::MissingChd);

  testutil::fs::create_directories(dir.path / "cave");
  testutil::write_bytes(dir.path / "cave" / "disk1.chd",
                        std::vector<uint8_t>(64, 0));
  report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path));
  REQUIRE(find(report, "cave")->status == openrom::MameAuditStatus::Complete);
  REQUIRE(find(report, "cave")->disks_checked == 1);

  const auto json = report.to_json();
  REQUIRE(json.contains("total_games"));
  REQUIRE(json.contains("health_percent"));
  REQUIRE(json["games"].is_array());
  REQUIRE(json["games"].size() == 4);
}

TEST_CASE("MAME auditor include_bios_sets and only_present_sets", "[mame]") {
  TempDir dir("openrom_mame_options");
  const auto dat = dir.path / "mame.xml";
  write_text(dat, dat_xml());
  make_zip(dir.path / "mslug.zip", {entry("201-p1.p1", {1, 2, 3, 4})});
  make_zip(dir.path / "neogeo.zip", {entry("sp-s2.sp1", {9, 9})});

  openrom::MameAuditOptions options;
  options.include_bios_sets = true;
  auto report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path), options);
  REQUIRE(report.total() == 5);
  REQUIRE(find(report, "neogeo")->status == openrom::MameAuditStatus::Complete);

  options.only_present_sets = true;
  report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path), options);
  REQUIRE(find(report, "mslug2") == nullptr);
}

TEST_CASE("MAME auditor flags CRC mismatch as incomplete", "[mame]") {
  TempDir dir("openrom_mame_crc");
  const auto dat = dir.path / "mame.xml";
  write_text(dat, dat_xml());
  make_zip(dir.path / "mslug.zip", {entry("201-p1.p1", {4, 3, 2, 1})});
  make_zip(dir.path / "neogeo.zip", {entry("sp-s2.sp1", {9, 9})});
  auto report = audit(openrom::to_utf8(dat), openrom::to_utf8(dir.path));
  REQUIRE(find(report, "mslug")->status ==
          openrom::MameAuditStatus::Incomplete);
  REQUIRE(find(report, "mslug")->missing_roms.front().reason ==
          "crc_mismatch");
}
