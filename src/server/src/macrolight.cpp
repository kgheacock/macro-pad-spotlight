#include "macrolight.hpp"
#include "common/common.hpp"
#include "utils.hpp"
#include <qcoreapplication.h>
#include <qlogging.h>
#include <qprocess.h>
#include <QProcessEnvironment>
#include <ranges>
#include <set>


namespace fs = std::filesystem;


fs::path Omnicast::runtimeDir() { return macrolight::runtimeDir(); }

fs::path Omnicast::dataDir() {
  return homeDir() / ".local" / "share" / "macrolight";
}

fs::path Omnicast::configDir() {
  return homeDir() / ".config" / "macrolight";
}

fs::path Omnicast::stateDir() { return macrolight::stateDir(); }

fs::path Omnicast::cacheDir() {
  return homeDir() / ".cache" / "macrolight";
}

fs::path Omnicast::dataHome() {
  return homeDir() / ".local" / "share";
}

fs::path Omnicast::bundleResourceDir() {
  // Inside MacroLight.app/Contents/MacOS/<exe>, Resources is one level up.
  auto const appDir = QCoreApplication::applicationDirPath().toStdString();
  return fs::path(appDir).parent_path() / "Resources";
}

std::vector<fs::path> Omnicast::systemDataDirs() {
  std::vector<fs::path> paths;
  if (auto bundle = bundleResourceDir(); !bundle.empty()) { paths.emplace_back(std::move(bundle)); }
  return paths;
}

std::vector<fs::path> Omnicast::dataSearchPaths(std::string_view subdir) {
  std::vector<fs::path> paths;
  auto const sub = fs::path(subdir);
  auto const user = dataDir() / sub;

  paths.reserve(1 + systemDataDirs().size());
  paths.emplace_back(user);
  for (auto const &dir : systemDataDirs()) {
    auto p = dir / sub;
    if (p != user) paths.emplace_back(std::move(p));
  }
  return paths;
}

std::string Omnicast::commandSocketName() { return macrolight::serverSocketName(); }
fs::path Omnicast::pidFile() { return runtimeDir() / "macrolight.pid"; }

void Omnicast::ensureDirectories() {
  for (auto const &dir : {runtimeDir(), dataDir(), stateDir(), configDir(), cacheDir()}) {
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec) { qWarning() << "Failed to create directory" << dir.c_str() << ec.message(); }
  }
}

std::vector<fs::path> Omnicast::systemPaths() {
  const char *path = getenv("PATH");

  if (!path) return {};

  std::set<fs::path> seen;
  std::vector<fs::path> paths;

  constexpr std::string_view sep = ":";

  for (const auto &part : std::views::split(std::string_view(path), sep)) {
    fs::path const path = std::string_view(part.begin(), part.end());

    if (seen.contains(path)) continue;

    seen.insert(path);
    paths.emplace_back(path);
  }

  return paths;
}
