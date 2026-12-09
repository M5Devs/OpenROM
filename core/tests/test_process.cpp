#include "catch.hpp"

#include <fstream>
#include <string>
#include <vector>

#include "process.h"
#include "test_util.h"

using namespace openrom;

#ifndef _WIN32

namespace {

void make_script(const testutil::fs::path& path, const std::string& body) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  out << "#!/bin/sh\n" << body;
  out.close();
  std::error_code ec;
  testutil::fs::permissions(path,
                            testutil::fs::perms::owner_exec |
                                testutil::fs::perms::group_exec |
                                testutil::fs::perms::others_exec,
                            testutil::fs::perm_options::add, ec);
}

}  // namespace

TEST_CASE("Process runner streams stdout/stderr and reports exit code") {
  testutil::TempDir tmp("process_runner");
  const auto script = tmp.path / "echoer.sh";
  make_script(script, "echo out-line\necho err-line >&2\nexit 3\n");

  std::vector<std::string> stdout_lines;
  std::vector<std::string> stderr_lines;
  const ProcessResult result = run_process(
      script.string(), {},
      [&](const std::string& line, bool is_stderr) {
        if (is_stderr) stderr_lines.push_back(line);
        else stdout_lines.push_back(line);
      });
  CHECK(result.started);
  CHECK(result.exit_code == 3);
  CHECK(stdout_lines == std::vector<std::string>{"out-line"});
  CHECK(stderr_lines == std::vector<std::string>{"err-line"});
  CHECK(result.stderr_tail.find("err-line") != std::string::npos);
}

TEST_CASE("Process runner honors the working directory") {
  testutil::TempDir tmp("process_cwd");
  const auto script = tmp.path / "pwd.sh";
  make_script(script, "pwd\n");

  std::string line;
  const ProcessResult result = run_process(
      script.string(), {}, [&](const std::string& value, bool) { line = value; },
      nullptr, tmp.path.string());
  CHECK(result.exit_code == 0);
  CHECK(testutil::fs::weakly_canonical(line) ==
        testutil::fs::weakly_canonical(tmp.path));
}
#endif  // _WIN32
