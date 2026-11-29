#include "wallpaper-manager.hpp"
#include <QtGlobal>
#include <filesystem>
#include "macos/mac-wallpaper-backend.hpp"

std::vector<std::unique_ptr<AbstractWallpaperBackend>> WallpaperManager::createCandidates() {
  // XXX - all new wallpaper backends must be added to this vector.
  // Running daemons take precedence over desktop environments.
  std::vector<std::unique_ptr<AbstractWallpaperBackend>> candidates;
  candidates.reserve(7);

  candidates.emplace_back(std::make_unique<MacWallpaperBackend>());

  return candidates;
}

AbstractWallpaperBackend *WallpaperManager::backend() {
  if (!m_resolved) {
    for (auto &candidate : createCandidates()) {
      if (candidate->isActivatable()) {
        m_backend = std::move(candidate);
        break;
      }
    }
    m_resolved = true;
  }

  return m_backend.get();
}

bool WallpaperManager::canSetWallpaper() { return backend() != nullptr; }

QFuture<std::expected<void, std::string>> WallpaperManager::setWallpaper(const WallpaperRequest &request) {
  auto makeError = [](std::string message) {
    return QtFuture::makeReadyValueFuture<std::expected<void, std::string>>(
        std::unexpected(std::move(message)));
  };

  auto *backend = this->backend();

  if (!backend)
    return makeError(tr("Setting the wallpaper is not supported in the current environment").toStdString());

  std::error_code ec;
  if (!std::filesystem::is_regular_file(request.path, ec)) {
    return makeError(tr("No such file: %1").arg(QString::fromStdString(request.path)).toStdString());
  }

  return backend->setWallpaper(request);
}
