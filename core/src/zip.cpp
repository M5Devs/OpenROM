#include "zip.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>

#include "common.h"
#include "miniz.h"

namespace openrom {
namespace {

namespace fs = std::filesystem;

std::string zip_error(mz_zip_archive& archive) {
  return std::string(mz_zip_get_error_string(archive.m_last_error));
}

std::string normalized_name(std::string name) {
  std::replace(name.begin(), name.end(), '\\', '/');
  return name;
}

bool path_within(const fs::path& base, const fs::path& candidate) {
  const std::string base_text = fs::weakly_canonical(base).string();
  const std::string candidate_text = fs::weakly_canonical(candidate).string();
  if (candidate_text == base_text) return true;
  const std::string prefix =
      base_text + std::string(1, static_cast<char>(fs::path::preferred_separator));
  return candidate_text.rfind(prefix, 0) == 0;
}

}  // namespace

bool is_safe_zip_path(const std::string& name) {
  if (name.empty()) return false;
  if (name.find('\0') != std::string::npos) return false;
  if (name.front() == '/' || name.front() == '\\') return false;
  if (name.size() >= 2 &&
      std::isalpha(static_cast<unsigned char>(name[0])) && name[1] == ':') {
    return false;
  }
  const std::string normalized = normalized_name(name);
  size_t start = 0;
  while (start <= normalized.size()) {
    const size_t slash = normalized.find('/', start);
    const std::string part =
        normalized.substr(start, slash == std::string::npos ? std::string::npos
                                                           : slash - start);
    if (part == "..") return false;
    if (slash == std::string::npos) break;
    start = slash + 1;
  }
  return true;
}

bool zip_create(const std::string& path,
                const std::vector<ZipEntry>& entries, std::string& error) {
  mz_zip_archive archive{};
  if (!mz_zip_writer_init_file(&archive, path.c_str(), 0)) {
    error = "Could not create ZIP: " + zip_error(archive);
    mz_zip_writer_end(&archive);
    return false;
  }
  for (const auto& entry : entries) {
    if (!is_safe_zip_path(entry.name)) {
      error = "Unsafe ZIP entry: " + entry.name;
      mz_zip_writer_end(&archive);
      return false;
    }
    std::string name = normalized_name(entry.name);
    if (entry.is_dir && (name.empty() || name.back() != '/')) name.push_back('/');
    const bool ok =
        entry.is_dir
            ? mz_zip_writer_add_mem(&archive, name.c_str(), nullptr, 0,
                                    MZ_NO_COMPRESSION)
            : mz_zip_writer_add_mem(
                  &archive, name.c_str(),
                  entry.data.empty() ? static_cast<const void*>("")
                                     : entry.data.data(),
                  entry.data.size(), MZ_BEST_COMPRESSION);
    if (!ok) {
      error = "Could not add ZIP entry " + name + ": " + zip_error(archive);
      mz_zip_writer_end(&archive);
      return false;
    }
  }
  if (!mz_zip_writer_finalize_archive(&archive)) {
    error = "Could not finalize ZIP: " + zip_error(archive);
    mz_zip_writer_end(&archive);
    return false;
  }
  mz_zip_writer_end(&archive);
  return true;
}

bool zip_list(const std::string& path, std::vector<ZipEntry>& entries,
              std::string& error) {
  entries.clear();
  mz_zip_archive archive{};
  if (!mz_zip_reader_init_file(&archive, path.c_str(), 0)) {
    error = "Could not open ZIP: " + zip_error(archive);
    mz_zip_reader_end(&archive);
    return false;
  }
  const mz_uint count = mz_zip_reader_get_num_files(&archive);
  for (mz_uint i = 0; i < count; ++i) {
    mz_zip_archive_file_stat stat{};
    if (!mz_zip_reader_file_stat(&archive, i, &stat)) {
      error = "Could not read ZIP entry: " + zip_error(archive);
      mz_zip_reader_end(&archive);
      return false;
    }
    ZipEntry entry;
    entry.name = normalized_name(stat.m_filename);
    entry.is_dir = mz_zip_reader_is_file_a_directory(&archive, i) != 0;
    entry.is_symlink =
        ((stat.m_external_attr >> 16) & 0xF000u) == 0xA000u;
    if (!entry.is_dir) {
      size_t size = 0;
      void* data = mz_zip_reader_extract_to_heap(&archive, i, &size, 0);
      if (!data) {
        error = "Could not extract ZIP entry " + entry.name + ": " +
                zip_error(archive);
        mz_zip_reader_end(&archive);
        return false;
      }
      entry.data.assign(static_cast<uint8_t*>(data),
                        static_cast<uint8_t*>(data) + size);
      mz_free(data);
    }
    entries.push_back(std::move(entry));
  }
  mz_zip_reader_end(&archive);
  return true;
}

bool zip_extract_to_dir(
    const std::string& archive, const std::string& output_dir,
    std::string& error,
    const std::function<void(size_t, size_t)>& progress) {
  std::vector<ZipEntry> entries;
  if (!zip_list(archive, entries, error)) return false;

  const fs::path base = fs::weakly_canonical(from_utf8(output_dir));
  std::error_code ec;
  fs::create_directories(base, ec);

  const size_t total = entries.empty() ? 1 : entries.size();
  for (size_t i = 0; i < entries.size(); ++i) {
    const auto& entry = entries[i];
    if (entry.is_symlink) {
      error = "Malicious archive entry detected (symlink): " + entry.name;
      return false;
    }
    if (!is_safe_zip_path(entry.name)) {
      error = "Malicious archive entry detected (Zip Slip): " + entry.name;
      return false;
    }
    const fs::path destination = base / from_utf8(entry.name);
    if (!path_within(base, destination)) {
      error = "Malicious archive entry detected (Zip Slip): " + entry.name;
      return false;
    }
    if (entry.is_dir) {
      fs::create_directories(destination, ec);
    } else {
      fs::create_directories(destination.parent_path(), ec);
      std::ofstream out(destination, std::ios::binary | std::ios::trunc);
      if (!out) {
        error = "Could not write extracted file: " + destination.string();
        return false;
      }
      out.write(reinterpret_cast<const char*>(entry.data.data()),
                static_cast<std::streamsize>(entry.data.size()));
    }
    if (progress) progress(i + 1, total);
  }
  return true;
}

bool zip_list_meta(const std::string& path, std::vector<ZipEntryMeta>& entries,
                   std::string& error) {
  entries.clear();
  mz_zip_archive archive{};
  if (!mz_zip_reader_init_file(&archive, path.c_str(), 0)) {
    error = "Cannot open ZIP archive: " + path;
    return false;
  }
  const mz_uint count = mz_zip_reader_get_num_files(&archive);
  entries.reserve(static_cast<size_t>(count));
  for (mz_uint i = 0; i < count; ++i) {
    mz_zip_archive_file_stat stat{};
    if (!mz_zip_reader_file_stat(&archive, i, &stat)) {
      mz_zip_reader_end(&archive);
      error = "Cannot read ZIP central directory: " + path;
      return false;
    }
    ZipEntryMeta entry;
    entry.name = stat.m_filename;
    entry.crc = stat.m_crc32;
    entry.size = stat.m_uncomp_size;
    entry.is_dir = stat.m_is_directory != 0;
    entry.is_symlink =
        ((stat.m_external_attr >> 16) & 0xF000u) == 0xA000u;
    entries.push_back(std::move(entry));
  }
  mz_zip_reader_end(&archive);
  return true;
}

}  // namespace openrom
