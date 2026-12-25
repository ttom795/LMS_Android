#include "util_env.h"

#include <array>
#include <filesystem>
#include <limits.h>
#include <mach-o/dyld.h>
#include <pthread.h>

namespace dxvk::env {

  std::string getExePath() {
    std::array<char, PATH_MAX> exePath = {};

    uint32_t size = exePath.size();
    if (_NSGetExecutablePath(exePath.data(), &size) != 0)
      return std::string();

    std::error_code ec;
    auto canonical = std::filesystem::weakly_canonical(exePath.data(), ec);
    return ec ? std::string(exePath.data()) : canonical.string();
  }


  void setThreadName(const std::string& name) {
    pthread_setname_np(name.c_str());
  }


  bool createDirectory(const std::string& path) {
    return std::filesystem::create_directories(path);
  }

}
