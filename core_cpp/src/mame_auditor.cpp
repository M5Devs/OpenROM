#include "mame_auditor.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>

#include "common.h"
#include "hash.h"
#include "xml.h"

namespace openrom {
namespace {

std::string now_iso8601() {
  const std::time_t now = std::time(nullptr);
  std::tm tm{};
#ifdef _WIN32
  gmtime_s(&tm, &now);
#else
  gmtime_r(&now, &tm);
#endif
  char buffer[32]{};
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", &tm);
  return buffer;
}

std::optional<std::string> null_if_empty(const std::string& value) {
  const std::string trimmed = trim(value);
  return trimmed.empty() ? std::nullopt : std::optional<std::string>(trimmed);
}

std::string normalise_crc(const std::string& value) {
  std::string crc = lower_ascii(trim(value));
  if (!crc.empty() && crc.size() < 8) crc.insert(crc.begin(), 8 - crc.size(), '0');
  return crc;
}

std::string basename_path(const std::string& value) {
  const auto slash = value.find_last_of("/\\");
  return slash == std::string::npos ? value : value.substr(slash + 1);
}

std::string stem_of(const std::string& path) {
  const std::string base = basename_path(path);
  const auto dot = base.find_last_of('.');
  return dot == std::string::npos ? base : base.substr(0, dot);
}

std::string attr(const xml::StartElement& element, const std::string& name) {
  for (const auto& item : element.attributes) {
    if (item.name == name) return item.value;
  }
  return "";
}

MameMachine machine_from(const xml::StartElement& element) {
  MameMachine machine;
  machine.name = attr(element, "name");
  machine.clone_of = null_if_empty(attr(element, "cloneof"));
  machine.rom_of = null_if_empty(attr(element, "romof"));
  machine.is_bios = attr(element, "isbios") == "yes";
  machine.is_device = attr(element, "isdevice") == "yes";
  return machine;
}

MameRom rom_from(const xml::StartElement& element) {
  MameRom rom;
  rom.name = attr(element, "name");
  const std::string size = trim(attr(element, "size"));
  if (!size.empty()) rom.size = std::strtoll(size.c_str(), nullptr, 10);
  rom.crc = normalise_crc(attr(element, "crc"));
  rom.sha1 = lower_ascii(trim(attr(element, "sha1")));
  rom.merge = null_if_empty(attr(element, "merge"));
  rom.region = null_if_empty(attr(element, "region"));
  return rom;
}

MameDisk disk_from(const xml::StartElement& element) {
  MameDisk disk;
  disk.name = attr(element, "name");
  disk.sha1 = lower_ascii(trim(attr(element, "sha1")));
  disk.merge = null_if_empty(attr(element, "merge"));
  return disk;
}

MameMissingEntry missing_rom(const MameRom& rom, const std::string& reason = "",
                             const std::string& actual_crc = "") {
  MameMissingEntry entry;
  entry.kind = "rom";
  entry.name = rom.name;
  entry.expected_size = rom.size;
  entry.expected_crc = rom.crc;
  if (!reason.empty()) entry.reason = reason;
  entry.actual_crc = actual_crc;
  return entry;
}

MameMissingEntry missing_disk(const std::string& name,
                              const std::string& reason = "",
                              const std::string& actual_sha1 = "") {
  MameMissingEntry entry;
  entry.kind = "disk";
  entry.name = name + ".chd";
  if (!reason.empty()) entry.reason = reason;
  entry.actual_sha1 = actual_sha1;
  return entry;
}

}  // namespace

nlohmann::json MameRom::to_json() const {
  nlohmann::json json{{"name", name}, {"size", size}, {"crc", crc},
                      {"sha1", sha1}};
  if (merge) json["merge"] = *merge;
  if (region) json["region"] = *region;
  return json;
}

nlohmann::json MameDisk::to_json() const {
  nlohmann::json json{{"name", name}, {"sha1", sha1}};
  if (merge) json["merge"] = *merge;
  return json;
}

nlohmann::json MameMachine::to_json() const {
  nlohmann::json json{{"name", name}, {"description", description},
                      {"isbios", is_bios}, {"isdevice", is_device},
                      {"roms", nlohmann::json::array()},
                      {"disks", nlohmann::json::array()}};
  if (clone_of) json["cloneof"] = *clone_of;
  if (rom_of) json["romof"] = *rom_of;
  for (const auto& rom : roms) json["roms"].push_back(rom.to_json());
  for (const auto& disk : disks) json["disks"].push_back(disk.to_json());
  return json;
}

const MameMachine* MameDat::find(const std::string& machine_name) const {
  const auto it = by_name.find(machine_name);
  return it == by_name.end() ? nullptr : &machines[it->second];
}

nlohmann::json MameDat::to_json() const {
  return {{"name", name}, {"description", description}, {"version", version},
          {"machine_count", machines.size()}};
}

bool parse_mame_dat(const std::string& dat_path, MameDat& out,
                    std::string& error,
                    const std::function<void(int)>& on_progress) {
  out = MameDat{};
  bool in_header = false;
  bool in_machine_description = false;
  std::string header_tag;
  std::optional<MameMachine> current;
  int machine_index = 0;

  const xml::StartHandler on_start = [&](const xml::StartElement& element) {
    if (element.name == "header") {
      in_header = true;
    } else if (element.name == "machine" || element.name == "game") {
      current = machine_from(element);
    } else if (element.name == "description") {
      if (in_header) header_tag = "description";
      else if (current) in_machine_description = true;
    } else if (element.name == "rom") {
      if (current) current->roms.push_back(rom_from(element));
    } else if (element.name == "disk") {
      if (current) current->disks.push_back(disk_from(element));
    } else if (in_header) {
      header_tag = element.name;
    }
  };
  const xml::EndHandler on_end = [&](const std::string& name) {
    if (name == "header") {
      in_header = false;
      header_tag.clear();
    } else if (name == "description") {
      if (in_machine_description) in_machine_description = false;
      else header_tag.clear();
    } else if (name == "machine" || name == "game") {
      if (current && !current->name.empty()) {
        out.by_name[current->name] = out.machines.size();
        out.machines.push_back(std::move(*current));
        ++machine_index;
        if (on_progress && machine_index % 1000 == 0) on_progress(machine_index);
      }
      current.reset();
    }
  };
  const xml::TextHandler on_text = [&](const std::string& raw) {
    const std::string text = trim(raw);
    if (text.empty()) return;
    if (in_machine_description && current) {
      if (current->description.empty()) current->description = text;
    } else if (in_header && !header_tag.empty()) {
      if (header_tag == "name" && out.name.empty()) out.name = text;
      else if (header_tag == "description" && out.description.empty())
        out.description = text;
      else if (header_tag == "version" && out.version.empty())
        out.version = text;
    }
  };

  if (!xml::scan_file(dat_path, on_start, on_end, on_text, error)) return false;
  if (out.name.empty()) out.name = stem_of(dat_path);
  if (out.description.empty()) out.description = out.name;
  if (on_progress && machine_index > 0) on_progress(machine_index);
  return true;
}

std::string mame_status_slug(MameAuditStatus status) {
  switch (status) {
    case MameAuditStatus::Complete: return "complete";
    case MameAuditStatus::MissingBios: return "missing_bios";
    case MameAuditStatus::MissingParent: return "missing_parent";
    case MameAuditStatus::Incomplete: return "incomplete";
    case MameAuditStatus::MissingChd: return "missing_chd";
    case MameAuditStatus::Missing: return "missing";
    case MameAuditStatus::Error: return "error";
  }
  return "error";
}

std::string mame_status_label(MameAuditStatus status) {
  switch (status) {
    case MameAuditStatus::Complete: return "🟢 Playable / Complete";
    case MameAuditStatus::MissingBios: return "🟡 Missing BIOS";
    case MameAuditStatus::MissingParent: return "🟡 Missing Parent";
    case MameAuditStatus::Incomplete: return "🔴 Incomplete";
    case MameAuditStatus::MissingChd: return "💽 Missing CHD";
    case MameAuditStatus::Missing: return "🔴 Missing Set";
    case MameAuditStatus::Error: return "⚠️ Unreadable";
  }
  return "⚠️ Unreadable";
}

nlohmann::json MameMissingEntry::to_json() const {
  nlohmann::json json{{"kind", kind}, {"name", name},
                      {"expected_size", expected_size},
                      {"expected_crc", expected_crc}, {"reason", reason}};
  if (!actual_crc.empty()) json["actual_crc"] = actual_crc;
  if (!actual_sha1.empty()) json["actual_sha1"] = actual_sha1;
  if (from_set) json["from_set"] = *from_set;
  return json;
}

nlohmann::json MameAuditResult::to_json() const {
  nlohmann::json json{{"name", name}, {"description", description},
                      {"status", mame_status_slug(status)},
                      {"status_label", mame_status_label(status)},
                      {"detail", detail}, {"is_clone", is_clone},
                      {"is_bios", is_bios}, {"roms_checked", roms_checked},
                      {"roms_present", roms_present},
                      {"disks_checked", disks_checked},
                      {"disks_present", disks_present}};
  if (!missing_bios.empty()) json["missing_bios"] = missing_bios;
  if (!missing_parents.empty()) json["missing_parents"] = missing_parents;
  if (!missing_roms.empty()) {
    json["missing_roms"] = nlohmann::json::array();
    for (const auto& entry : missing_roms) json["missing_roms"].push_back(entry.to_json());
  }
  if (!missing_disks.empty()) {
    json["missing_disks"] = nlohmann::json::array();
    for (const auto& entry : missing_disks) json["missing_disks"].push_back(entry.to_json());
  }
  return json;
}

int MameAuditReport::count_of(MameAuditStatus status) const {
  return static_cast<int>(std::count_if(
      results.begin(), results.end(),
      [&](const MameAuditResult& item) { return item.status == status; }));
}
int MameAuditReport::complete_count() const { return count_of(MameAuditStatus::Complete); }
int MameAuditReport::missing_bios_count() const { return count_of(MameAuditStatus::MissingBios); }
int MameAuditReport::missing_parent_count() const { return count_of(MameAuditStatus::MissingParent); }
int MameAuditReport::incomplete_count() const { return count_of(MameAuditStatus::Incomplete); }
int MameAuditReport::missing_chd_count() const { return count_of(MameAuditStatus::MissingChd); }
int MameAuditReport::missing_count() const { return count_of(MameAuditStatus::Missing); }
int MameAuditReport::error_count() const { return count_of(MameAuditStatus::Error); }
double MameAuditReport::health_percent() const {
  return results.empty() ? 0.0
                         : static_cast<double>(complete_count()) /
                               static_cast<double>(results.size()) * 100.0;
}
nlohmann::json MameAuditReport::to_json() const {
  nlohmann::json games = nlohmann::json::array();
  for (const auto& result : results) games.push_back(result.to_json());
  return {{"dat", dat_name},
          {"folder", folder},
          {"generated_at", generated_at},
          {"total_games", total()},
          {"skipped_devices", skipped_devices},
          {"complete", complete_count()},
          {"missing_bios", missing_bios_count()},
          {"missing_parent", missing_parent_count()},
          {"incomplete", incomplete_count()},
          {"missing_chd", missing_chd_count()},
          {"missing_set", missing_count()},
          {"errors", error_count()},
          {"health_percent", std::round(health_percent() * 10.0) / 10.0},
          {"games", games}};
}

MameAuditor::MameAuditor(const MameDat& dat, MameAuditOptions options)
    : dat_(dat), options_(options) {}

void MameAuditor::index_folder(const std::string& folder) {
  zip_by_slug_lower_.clear();
  chd_by_path_lower_.clear();
  chd_by_base_lower_.clear();
  std::error_code ec;
  const fs::path root = from_utf8(folder);
  if (!fs::is_directory(root, ec)) return;
  for (const auto& entry : fs::directory_iterator(root, ec)) {
    if (ec) break;
    if (entry.is_regular_file(ec)) {
      const std::string base = basename_path(to_utf8(entry.path()));
      const std::string ext = lower_ascii(from_utf8(base).extension().string());
      if (ext == ".zip") zip_by_slug_lower_[lower_ascii(stem_of(base))] = to_utf8(entry.path());
      else if (ext == ".chd") chd_by_base_lower_[lower_ascii(base)] = to_utf8(entry.path());
    } else if (entry.is_directory(ec)) {
      const std::string sub_name = basename_path(to_utf8(entry.path()));
      std::error_code sub_ec;
      for (const auto& sub : fs::directory_iterator(entry.path(), sub_ec)) {
        if (sub_ec) break;
        if (!sub.is_regular_file(sub_ec)) continue;
        const std::string chd_base = basename_path(to_utf8(sub.path()));
        if (lower_ascii(from_utf8(chd_base).extension().string()) != ".chd") continue;
        chd_by_path_lower_[lower_ascii(sub_name + "/" + chd_base)] = to_utf8(sub.path());
        chd_by_base_lower_.emplace(lower_ascii(chd_base), to_utf8(sub.path()));
      }
    }
  }
}

const std::string* MameAuditor::zip_path_for(const std::string& slug) const {
  const auto it = zip_by_slug_lower_.find(lower_ascii(slug));
  return it == zip_by_slug_lower_.end() ? nullptr : &it->second;
}

const std::vector<ZipEntryMeta>* MameAuditor::entries_for(const std::string& slug) {
  const std::string* path = zip_path_for(slug);
  if (!path) return nullptr;
  const auto cached = zip_cache_.find(*path);
  if (cached != zip_cache_.end()) return &cached->second;
  std::vector<ZipEntryMeta> entries;
  std::string error;
  if (!zip_list_meta(*path, entries, error)) entries.clear();
  auto inserted = zip_cache_.emplace(*path, std::move(entries));
  return &inserted.first->second;
}

std::string MameAuditor::find_chd(const std::string& machine,
                                  const std::string& disk) const {
  const auto in_sub = chd_by_path_lower_.find(lower_ascii(machine + "/" + disk + ".chd"));
  if (in_sub != chd_by_path_lower_.end()) return in_sub->second;
  const auto flat = chd_by_base_lower_.find(lower_ascii(disk + ".chd"));
  return flat == chd_by_base_lower_.end() ? "" : flat->second;
}

const ZipEntryMeta* MameAuditor::find_entry(const std::vector<ZipEntryMeta>& entries,
                                            const std::string& rom_name) {
  const std::string target = lower_ascii(basename_path(rom_name));
  for (const auto& entry : entries) {
    if (lower_ascii(basename_path(entry.name)) == target) return &entry;
  }
  return nullptr;
}

bool MameAuditor::entry_matches(const ZipEntryMeta& entry, const MameRom& rom) const {
  if (rom.size > 0 && entry.size != static_cast<uint64_t>(rom.size)) return false;
  if (options_.verify_crc && !rom.crc.empty()) {
    char crc[9]{};
    std::snprintf(crc, sizeof(crc), "%08x", entry.crc);
    if (lower_ascii(crc) != rom.crc) return false;
  }
  return true;
}

bool MameAuditor::bios_set_complete(const std::string& slug) {
  const MameMachine* machine = dat_.find(slug);
  if (!machine) return zip_path_for(slug) != nullptr;
  const auto* entries = entries_for(slug);
  if (!entries) return false;
  for (const auto& rom : machine->roms) {
    if (rom.merge && !rom.merge->empty()) continue;
    const auto* entry = find_entry(*entries, rom.name);
    if (!entry || !entry_matches(*entry, rom)) return false;
  }
  return true;
}

MameAuditResult MameAuditor::audit_machine(const MameMachine& machine) {
  MameAuditResult result;
  result.name = machine.name;
  result.description = machine.description;
  result.is_clone = machine.is_clone();
  result.is_bios = machine.is_bios;

  const std::string* zip_path = zip_path_for(machine.name);
  std::vector<MameDisk> own_disks;
  for (const auto& disk : machine.disks) {
    if (!disk.merge || disk.merge->empty()) own_disks.push_back(disk);
  }
  if (!zip_path && own_disks.empty() && !options_.report_missing_sets) {
    result.status = MameAuditStatus::Complete;
    result.detail = "No zip present (not reported)";
    return result;
  }

  const std::vector<ZipEntryMeta>* entries = nullptr;
  if (zip_path) {
    entries = entries_for(machine.name);
    if (!entries || entries->empty()) {
      result.status = MameAuditStatus::Error;
      result.detail = "Zip archive could not be read: " + basename_path(*zip_path);
      return result;
    }
  }

  std::vector<MameRom> own_roms;
  for (const auto& rom : machine.roms) {
    if (!rom.merge || rom.merge->empty()) own_roms.push_back(rom);
  }
  for (const auto& rom : own_roms) {
    ++result.roms_checked;
    if (!entries) {
      result.missing_roms.push_back(missing_rom(rom));
      continue;
    }
    const auto* entry = find_entry(*entries, rom.name);
    if (!entry) {
      result.missing_roms.push_back(missing_rom(rom));
      continue;
    }
    if (!entry_matches(*entry, rom)) {
      char crc[9]{};
      std::snprintf(crc, sizeof(crc), "%08x", entry->crc);
      result.missing_roms.push_back(missing_rom(rom, "crc_mismatch", crc));
      continue;
    }
    ++result.roms_present;
  }

  if (machine.rom_of && !machine.rom_of->empty() &&
      machine.rom_of != machine.clone_of) {
    if (!zip_path_for(*machine.rom_of) || !bios_set_complete(*machine.rom_of)) {
      result.missing_bios.push_back(*machine.rom_of);
    }
  }

  if (machine.is_clone()) {
    const std::string& parent = *machine.clone_of;
    if (!zip_path_for(parent)) {
      const bool borrows = std::any_of(
          machine.roms.begin(), machine.roms.end(),
          [](const MameRom& rom) { return rom.merge && !rom.merge->empty(); });
      if (borrows || machine.rom_of == machine.clone_of) {
        result.missing_parents.push_back(parent);
      }
    } else if (!bios_set_complete(parent)) {
      result.missing_parents.push_back(parent);
    }
  }

  for (const auto& disk : own_disks) {
    ++result.disks_checked;
    const std::string chd = find_chd(machine.name, disk.name);
    if (chd.empty()) {
      result.missing_disks.push_back(missing_disk(disk.name));
      continue;
    }
    if (!disk.sha1.empty()) {
      const std::string actual = read_chd_sha1(chd);
      if (!actual.empty() && lower_ascii(actual) != lower_ascii(disk.sha1)) {
        result.missing_disks.push_back(
            missing_disk(disk.name, "sha1_mismatch", actual));
        continue;
      }
    }
    ++result.disks_present;
  }

  if (!zip_path && !own_roms.empty()) {
    result.status = MameAuditStatus::Missing;
    result.detail = "No " + machine.name + ".zip in folder";
  } else if (!result.missing_bios.empty()) {
    result.status = MameAuditStatus::MissingBios;
    result.detail = "Missing required BIOS: ";
    for (size_t i = 0; i < result.missing_bios.size(); ++i) {
      if (i) result.detail += ", ";
      result.detail += result.missing_bios[i] + ".zip";
    }
  } else if (!result.missing_parents.empty()) {
    result.status = MameAuditStatus::MissingParent;
    result.detail = "Clone missing parent set: ";
    for (size_t i = 0; i < result.missing_parents.size(); ++i) {
      if (i) result.detail += ", ";
      result.detail += result.missing_parents[i] + ".zip";
    }
  } else if (!result.missing_roms.empty()) {
    result.status = MameAuditStatus::Incomplete;
    result.detail = std::to_string(result.missing_roms.size()) + " of " +
                    std::to_string(result.roms_checked) +
                    " ROM chip(s) missing or mismatched";
  } else if (!result.missing_disks.empty()) {
    result.status = MameAuditStatus::MissingChd;
    result.detail = "Missing CHD: ";
    for (size_t i = 0; i < result.missing_disks.size(); ++i) {
      if (i) result.detail += ", ";
      result.detail += result.missing_disks[i].name;
    }
  } else {
    result.status = MameAuditStatus::Complete;
    if (result.roms_checked == 0 && result.disks_checked == 0) {
      result.detail = "No ROMs or disks declared";
    } else {
      result.detail = "All " + std::to_string(result.roms_checked) + " ROM(s)";
      if (result.disks_checked > 0) {
        result.detail += " and " + std::to_string(result.disks_checked) + " disk(s)";
      }
      result.detail += " present";
    }
  }
  return result;
}

void MameAuditor::audit(const std::string& folder, MameAuditReport& report,
                        const std::function<void(int, int)>& on_progress) {
  index_folder(folder);
  std::vector<const MameMachine*> targets;
  int skipped = 0;
  for (const auto& machine : dat_.machines) {
    if ((machine.is_bios || machine.is_device) && !options_.include_bios_sets) {
      ++skipped;
      continue;
    }
    if (options_.only_present_sets && !zip_path_for(machine.name)) continue;
    targets.push_back(&machine);
  }
  report = MameAuditReport{};
  report.dat_name = dat_.name;
  report.folder = folder;
  report.skipped_devices = skipped;
  report.generated_at = now_iso8601();
  report.results.reserve(targets.size());
  int done = 0;
  for (const auto* machine : targets) {
    report.results.push_back(audit_machine(*machine));
    ++done;
    if (on_progress && done % 200 == 0) on_progress(done, static_cast<int>(targets.size()));
  }
  if (on_progress && done > 0) on_progress(done, static_cast<int>(targets.size()));
}

void MameAuditor::dispose() { zip_cache_.clear(); }

bool audit_mame_collection(
    const std::string& dat_path, const std::string& folder,
    const MameAuditOptions& options, MameAuditReport& report, std::string& error,
    const std::function<void(const std::string&, int, int)>& on_progress) {
  MameDat dat;
  if (!parse_mame_dat(dat_path, dat, error, [&](int count) {
        if (on_progress) on_progress("parse", count, 0);
      })) {
    return false;
  }
  MameAuditor auditor(dat, options);
  auditor.audit(folder, report, [&](int done, int total) {
    if (on_progress) on_progress("audit", done, total);
  });
  auditor.dispose();
  return true;
}

std::vector<ZipEntryMeta> read_zip_entries(const std::string& zip_path) {
  std::vector<ZipEntryMeta> entries;
  std::string error;
  if (!zip_list_meta(zip_path, entries, error)) return {};
  std::vector<ZipEntryMeta> flat;
  for (auto& entry : entries) {
    if (entry.is_dir) continue;
    entry.name = basename_path(entry.name);
    flat.push_back(std::move(entry));
  }
  return flat;
}

std::string read_chd_sha1(const std::string& chd_path) {
  std::ifstream in(from_utf8(chd_path), std::ios::binary);
  if (!in) return "";
  std::vector<uint8_t> raw(124, 0);
  in.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(raw.size()));
  const size_t got = static_cast<size_t>(in.gcount());
  if (got < 16 || std::memcmp(raw.data(), "MComprHD", 8) != 0) return "";
  auto be32 = [&](size_t offset) {
    return (static_cast<uint32_t>(raw[offset]) << 24) |
           (static_cast<uint32_t>(raw[offset + 1]) << 16) |
           (static_cast<uint32_t>(raw[offset + 2]) << 8) |
           static_cast<uint32_t>(raw[offset + 3]);
  };
  const uint32_t version = be32(12);
  size_t sha_offset = 0;
  if (version == 5 && got >= 104) sha_offset = 84;
  else if (version == 4 && got >= 68) sha_offset = 48;
  else return "";
  static const char* digits = "0123456789abcdef";
  std::string out;
  out.reserve(40);
  for (size_t i = 0; i < 20; ++i) {
    out.push_back(digits[raw[sha_offset + i] >> 4]);
    out.push_back(digits[raw[sha_offset + i] & 0x0F]);
  }
  return out;
}

}  // namespace openrom
