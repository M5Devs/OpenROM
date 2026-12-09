#include "catch.hpp"

#include <cstdlib>
#include <string>

#include "test_util.h"
#include "tools.h"

using namespace openrom;

namespace {

void set_env(const char* key, const std::string& value) {
#ifdef _WIN32
  _putenv_s(key, value.c_str());
#else
  setenv(key, value.c_str(), 1);
#endif
}

void unset_env(const char* key) {
#ifdef _WIN32
  _putenv_s(key, "");
#else
  unsetenv(key);
#endif
}

}  // namespace

TEST_CASE("Tool resolver honors environment overrides") {
  testutil::TempDir tmp("tools_env");
  const auto tool = tmp.path / "mock_tool";
  testutil::write_bytes(tool, {});
  set_env("OPENROM_MAXCSO", tool.string());
  ToolResolver resolver;
  CHECK(resolver.resolve("maxcso") == tool.string());
  unset_env("OPENROM_MAXCSO");
}

TEST_CASE("Tool resolver selects chdman-simd on x86_64 and falls back") {
  testutil::TempDir tmp("tools_simd");
  const auto simd = tmp.path / "chdman-simd";
  const auto regular = tmp.path / "chdman";
  testutil::write_bytes(simd, {});
  testutil::write_bytes(regular, {});
  set_env("OPENROM_CHDMAN_SIMD", simd.string());
  set_env("OPENROM_CHDMAN", regular.string());

  ToolResolver resolver;
  if (ToolResolver::is_x86_64()) {
    CHECK(resolver.chdman(true) == simd.string());
  } else {
    CHECK(resolver.chdman(true) == regular.string());
  }
  CHECK(resolver.chdman(false) == regular.string());
  unset_env("OPENROM_CHDMAN_SIMD");
  unset_env("OPENROM_CHDMAN");
}

TEST_CASE("Tool resolver falls back from nintool to nodtool") {
  testutil::TempDir tmp("tools_nintool");
  const auto nodtool = tmp.path / "nodtool";
  testutil::write_bytes(nodtool, {});
  set_env("OPENROM_NODTOOL", nodtool.string());
  unset_env("OPENROM_NINTOOL");
  ToolResolver resolver;
  CHECK(resolver.nintool() == nodtool.string());
  unset_env("OPENROM_NODTOOL");
}

TEST_CASE("Tool resolver honors OPENROM_7Z") {
  testutil::TempDir tmp("tools_7z");
  const auto seven_zip = tmp.path / "7zz";
  testutil::write_bytes(seven_zip, {});
  set_env("OPENROM_7Z", seven_zip.string());
  ToolResolver resolver;
  CHECK(resolver.seven_zip() == seven_zip.string());
  unset_env("OPENROM_7Z");
}
