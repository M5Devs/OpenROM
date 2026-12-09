#include "process.h"

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <filesystem>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>

#include <mutex>
#ifdef _WIN32
#include <process.h>
#endif
#include <thread>
#else
#include <csignal>
#include <fcntl.h>
#include <poll.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace openrom {
namespace {

void append_tail(std::string& tail, const std::string& line) {
  tail += line;
  tail += '\n';
  if (tail.size() > 8192) {
    const auto newline = tail.find('\n', tail.size() - 4096);
    tail.erase(0, newline == std::string::npos ? tail.size() - 4096
                                               : newline + 1);
  }
}

void emit_lines(std::string& buffer, bool is_stderr,
                const ProcessLineCallback& on_line, std::string& stderr_tail) {
  size_t start = 0;
  for (size_t i = 0; i < buffer.size(); ++i) {
    if (buffer[i] != '\n' && buffer[i] != '\r') continue;
    const std::string line = buffer.substr(start, i - start);
    if (!line.empty() && on_line) on_line(line, is_stderr);
    if (is_stderr) append_tail(stderr_tail, line);
    if (buffer[i] == '\r' && i + 1 < buffer.size() && buffer[i + 1] == '\n') {
      ++i;
    }
    start = i + 1;
  }
  buffer.erase(0, start);
}

}  // namespace

#ifndef _WIN32

ProcessResult run_process(const std::string& program,
                          const std::vector<std::string>& args,
                          const ProcessLineCallback& on_line,
                          const std::atomic<bool>* stop_flag,
                          const std::string& working_dir) {
  ProcessResult result;
  if (program.empty()) {
    result.error = "Tool path is empty";
    return result;
  }
  if (std::filesystem::path(program).is_absolute() &&
      !std::filesystem::exists(program)) {
    result.error = "Tool not found: " + program;
    return result;
  }

  int out_pipe[2] = {-1, -1};
  int err_pipe[2] = {-1, -1};
  if (pipe(out_pipe) != 0 || pipe(err_pipe) != 0) {
    result.error = std::string("pipe failed: ") + std::strerror(errno);
    if (out_pipe[0] >= 0) {
      close(out_pipe[0]);
      close(out_pipe[1]);
    }
    return result;
  }

  std::vector<std::string> argv_storage;
  argv_storage.push_back(program);
  argv_storage.insert(argv_storage.end(), args.begin(), args.end());
  std::vector<char*> argv;
  argv.reserve(argv_storage.size() + 1);
  for (auto& value : argv_storage) argv.push_back(const_cast<char*>(value.c_str()));
  argv.push_back(nullptr);

  const pid_t pid = fork();
  if (pid < 0) {
    result.error = std::string("fork failed: ") + std::strerror(errno);
    close(out_pipe[0]);
    close(out_pipe[1]);
    close(err_pipe[0]);
    close(err_pipe[1]);
    return result;
  }
  if (pid == 0) {
    close(out_pipe[0]);
    close(err_pipe[0]);
    dup2(out_pipe[1], STDOUT_FILENO);
    dup2(err_pipe[1], STDERR_FILENO);
    close(out_pipe[1]);
    close(err_pipe[1]);
    if (!working_dir.empty() && chdir(working_dir.c_str()) != 0) {
      _exit(126);
    }
    execvp(program.c_str(), argv.data());
    _exit(127);
  }

  close(out_pipe[1]);
  close(err_pipe[1]);
  fcntl(out_pipe[0], F_SETFL, O_NONBLOCK);
  fcntl(err_pipe[0], F_SETFL, O_NONBLOCK);

  result.started = true;
  std::string out_buffer;
  std::string err_buffer;
  bool terminated = false;

  struct pollfd fds[2] = {{out_pipe[0], POLLIN, 0}, {err_pipe[0], POLLIN, 0}};
  int open_count = 2;
  while (open_count > 0) {
    if (stop_flag && stop_flag->load()) {
      kill(pid, SIGTERM);
      terminated = true;
      break;
    }
    const int ready = poll(fds, 2, 100);
    if (ready < 0) {
      if (errno == EINTR) continue;
      break;
    }
    if (ready == 0) continue;
    for (int i = 0; i < 2; ++i) {
      if (fds[i].fd < 0) continue;
      if ((fds[i].revents & (POLLIN | POLLHUP | POLLERR)) == 0) continue;
      char chunk[8192];
      const ssize_t got = read(fds[i].fd, chunk, sizeof(chunk));
      if (got > 0) {
        std::string& buffer = (i == 0) ? out_buffer : err_buffer;
        buffer.append(chunk, static_cast<size_t>(got));
        emit_lines(buffer, i == 1, on_line, result.stderr_tail);
      } else if (got == 0) {
        close(fds[i].fd);
        fds[i].fd = -1;
        --open_count;
        std::string& buffer = (i == 0) ? out_buffer : err_buffer;
        if (!buffer.empty()) {
          if (on_line) on_line(buffer, i == 1);
          if (i == 1) append_tail(result.stderr_tail, buffer);
          buffer.clear();
        }
      } else if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
        close(fds[i].fd);
        fds[i].fd = -1;
        --open_count;
      }
    }
  }

  if (fds[0].fd >= 0) close(fds[0].fd);
  if (fds[1].fd >= 0) close(fds[1].fd);

  if (terminated) {
    int status = 0;
    for (int i = 0; i < 10; ++i) {
      const pid_t done = waitpid(pid, &status, WNOHANG);
      if (done == pid) break;
      usleep(50 * 1000);
    }
    if (waitpid(pid, &status, WNOHANG) == 0) {
      kill(pid, SIGKILL);
      waitpid(pid, &status, 0);
    }
    result.error = "Process terminated by user";
    result.exit_code = -1;
    return result;
  }

  int status = 0;
  if (waitpid(pid, &status, 0) < 0) {
    result.error = std::string("waitpid failed: ") + std::strerror(errno);
    return result;
  }
  if (WIFEXITED(status)) {
    result.exit_code = WEXITSTATUS(status);
  } else if (WIFSIGNALED(status)) {
    result.exit_code = 128 + WTERMSIG(status);
  }
  if (result.exit_code == 127) {
    result.error = "Tool not found: " + program;
  }
  return result;
}

#else

namespace {

std::wstring utf8_to_wide(const std::string& value) {
  if (value.empty()) return {};
  const int size = MultiByteToWideChar(CP_UTF8, 0, value.c_str(),
                                       static_cast<int>(value.size()), nullptr, 0);
  std::wstring out(static_cast<size_t>(size), L'\0');
  MultiByteToWideChar(CP_UTF8, 0, value.c_str(), static_cast<int>(value.size()),
                      out.data(), size);
  return out;
}

std::string quote_windows_arg(const std::string& value) {
  if (value.empty()) return "\"\"";
  bool needs_quotes = false;
  for (char c : value) {
    if (c == ' ' || c == '\t' || c == '"') {
      needs_quotes = true;
      break;
    }
  }
  if (!needs_quotes) return value;
  std::string out = "\"";
  size_t backslashes = 0;
  for (char c : value) {
    if (c == '\\') {
      ++backslashes;
    } else if (c == '"') {
      out.append(backslashes * 2 + 1, '\\');
      out.push_back('"');
      backslashes = 0;
    } else {
      out.append(backslashes, '\\');
      backslashes = 0;
      out.push_back(c);
    }
  }
  out.append(backslashes * 2, '\\');
  out.push_back('"');
  return out;
}

void read_pipe(HANDLE pipe, bool is_stderr, const ProcessLineCallback& on_line,
               std::string& stderr_tail, std::mutex& mutex,
               std::atomic<bool>* stop_flag) {
  std::string buffer;
  char chunk[8192];
  DWORD read = 0;
  while (true) {
    if (stop_flag && stop_flag->load()) break;
    if (!ReadFile(pipe, chunk, sizeof(chunk), &read, nullptr) || read == 0) break;
    buffer.append(chunk, read);
    std::lock_guard<std::mutex> lock(mutex);
    emit_lines(buffer, is_stderr, on_line, stderr_tail);
  }
  if (!buffer.empty()) {
    std::lock_guard<std::mutex> lock(mutex);
    if (on_line) on_line(buffer, is_stderr);
    if (is_stderr) append_tail(stderr_tail, buffer);
  }
  CloseHandle(pipe);
}

}  // namespace

ProcessResult run_process(const std::string& program,
                          const std::vector<std::string>& args,
                          const ProcessLineCallback& on_line,
                          const std::atomic<bool>* stop_flag,
                          const std::string& working_dir) {
  ProcessResult result;
  if (program.empty()) {
    result.error = "Tool path is empty";
    return result;
  }

  SECURITY_ATTRIBUTES attributes{};
  attributes.nLength = sizeof(attributes);
  attributes.bInheritHandle = TRUE;
  HANDLE out_read = nullptr, out_write = nullptr;
  HANDLE err_read = nullptr, err_write = nullptr;
  if (!CreatePipe(&out_read, &out_write, &attributes, 0) ||
      !CreatePipe(&err_read, &err_write, &attributes, 0)) {
    result.error = "CreatePipe failed";
    return result;
  }
  SetHandleInformation(out_read, HANDLE_FLAG_INHERIT, 0);
  SetHandleInformation(err_read, HANDLE_FLAG_INHERIT, 0);

  std::string command = quote_windows_arg(program);
  for (const auto& arg : args) {
    command += " ";
    command += quote_windows_arg(arg);
  }
  std::wstring wide_command = utf8_to_wide(command);
  std::wstring wide_working = utf8_to_wide(working_dir);

  STARTUPINFOW startup{};
  startup.cb = sizeof(startup);
  startup.dwFlags = STARTF_USESTDHANDLES;
  startup.hStdOutput = out_write;
  startup.hStdError = err_write;
  startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
  PROCESS_INFORMATION process{};

  const BOOL created = CreateProcessW(
      nullptr, wide_command.data(), nullptr, nullptr, TRUE,
      CREATE_NO_WINDOW, nullptr,
      wide_working.empty() ? nullptr : wide_working.c_str(), &startup, &process);
  CloseHandle(out_write);
  CloseHandle(err_write);
  if (!created) {
    result.error = "CreateProcess failed: " + std::to_string(GetLastError());
    CloseHandle(out_read);
    CloseHandle(err_read);
    return result;
  }

  result.started = true;
  std::mutex mutex;
  std::thread out_thread(read_pipe, out_read, false, std::cref(on_line),
                         std::ref(result.stderr_tail), std::ref(mutex),
                         const_cast<std::atomic<bool>*>(stop_flag));
  std::thread err_thread(read_pipe, err_read, true, std::cref(on_line),
                         std::ref(result.stderr_tail), std::ref(mutex),
                         const_cast<std::atomic<bool>*>(stop_flag));

  bool terminated = false;
  while (true) {
    const DWORD waited = WaitForSingleObject(process.hProcess, 100);
    if (waited == WAIT_OBJECT_0) break;
    if (stop_flag && stop_flag->load()) {
      TerminateProcess(process.hProcess, 1);
      terminated = true;
      break;
    }
  }
  out_thread.join();
  err_thread.join();
  DWORD exit_code = 0;
  GetExitCodeProcess(process.hProcess, &exit_code);
  CloseHandle(process.hProcess);
  CloseHandle(process.hThread);
  result.exit_code = static_cast<int>(exit_code);
  if (terminated) {
    result.error = "Process terminated by user";
    result.exit_code = -1;
  }
  return result;
}

#endif

}  // namespace openrom
