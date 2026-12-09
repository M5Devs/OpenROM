#pragma once

#include <atomic>
#include <functional>
#include <string>
#include <vector>

namespace openrom {

struct ProcessResult {
  bool started = false;
  int exit_code = -1;
  std::string error;
  std::string stderr_tail;
};

using ProcessLineCallback =
    std::function<void(const std::string& line, bool is_stderr)>;

ProcessResult run_process(const std::string& program,
                          const std::vector<std::string>& args,
                          const ProcessLineCallback& on_line,
                          const std::atomic<bool>* stop_flag = nullptr,
                          const std::string& working_dir = {});

}  // namespace openrom
