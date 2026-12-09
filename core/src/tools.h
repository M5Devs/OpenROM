#pragma once

#include <string>
#include <utility>
#include <vector>

namespace openrom {

class ToolResolver {
 public:
  ToolResolver();

  void set_override(const std::string& tool, const std::string& path);
  std::string resolve(const std::string& tool) const;
  std::string chdman(bool simd) const;
  std::string nintool() const;
  std::string seven_zip() const;
  bool simd_available() const;

  static bool is_x86_64();

 private:
  std::string find(const std::string& tool) const;
  std::string env_value(const std::string& tool) const;
  std::string config_value(const std::string& tool) const;
  std::string bundled_path(const std::string& tool) const;
  std::string path_lookup(const std::string& name) const;

  std::string executable_dir_;
  std::string config_path_;
  std::vector<std::pair<std::string, std::string>> overrides_;
};

}  // namespace openrom
