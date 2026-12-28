#include "common/common.hpp"
#include <algorithm>
#include <clocale>
#include <cstdlib>
#include <filesystem>
#include <string_view>
#include <sstream>
#include <string>
#include <vector>

#include <climits>
#include <mach-o/dyld.h>


namespace fs = std::filesystem;

namespace macrolight {
bool isAppDeeplink(std::string_view url) {
  return std::ranges::any_of(APP_SCHEMES, [&](std::string_view scheme) {
    return url.starts_with(scheme) && url.substr(scheme.size()).starts_with(":/");
  });
}

void enableUtf8() {
}

fs::path selfPath() {
  char buf[PATH_MAX];
  uint32_t size = sizeof(buf);
  std::error_code ec;
  if (_NSGetExecutablePath(buf, &size) == 0) return fs::weakly_canonical(buf, ec);

  std::string dyn(size, '\0');
  if (_NSGetExecutablePath(dyn.data(), &size) != 0) return {};
  return fs::weakly_canonical(dyn.c_str(), ec);
}

std::vector<fs::path> helperProgramCandidates(std::string_view program) {
  const auto self = selfPath().parent_path();
  fs::path name{program};


  std::vector<fs::path> candidates;
  candidates.reserve(3);

  candidates.emplace_back(self / name);
  candidates.emplace_back(self.parent_path() / MACROLIGHT_LIBEXECDIR / name);
  candidates.emplace_back(fs::path{MACROLIGHT_LIBEXEC_PATH} / name);
  return candidates;
}

std::string slurp(std::istream &is) {
  std::ostringstream oss;
  oss << is.rdbuf();
  return oss.str();
}

/**
 * MacroLight relies on a lot of small programs in order to provide various pieces of functionnality
 * such as snippet expansion, clipboard history, or simply launching the server from the CLI.
 * This helper attempts to locate the full pat/h of the binary using only its name, relative to where
 * the caller executable is located.
 */
std::optional<fs::path> findHelperProgram(std::string_view program) {
  std::error_code ec;

  for (const auto &path : helperProgramCandidates(program)) {
    if (fs::is_regular_file(path, ec)) return path;
  }

  return {};
}

fs::path runtimeDir() {
  if (const char *t = std::getenv("TMPDIR")) return fs::path(t) / "macrolight";
  return "/tmp/macrolight";
}

fs::path stateDir() {
  if (const char *h = std::getenv("HOME")) return fs::path(h) / ".local" / "state" / "macrolight";
  return "/tmp/macrolight";
}

fs::path logFilePath() { return stateDir() / "macrolight.log"; }

fs::path serverSocketPath() { return runtimeDir() / "macrolight.sock"; }

std::string currentUserName() {
  if (const char *u = std::getenv("USER")) return u;
  if (const char *u = std::getenv("LOGNAME")) return u;
  return "default";
}

std::string serverSocketName() { return serverSocketPath().string(); }

std::optional<fs::path> findServerBinary() {
  // Inside a .app bundle the server is renamed to "MacroLight" (matches
  // CFBundleExecutable). Flat dev builds keep the Linux name "macrolight-server".
  const auto self = selfPath();
  if (self.parent_path().filename() == "MacOS") { return findHelperProgram("MacroLight"); }
  return findHelperProgram("macrolight-server");
}

}; // namespace macrolight
