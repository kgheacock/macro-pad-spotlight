#pragma once
#include <QtGlobal>
#include <qguiapplication.h>
#include "xdgpp/env/env.hpp"
#include <QString>
#include <QGuiApplication>
#include <QProcess>
#include <QProcessEnvironment>
#include <QStandardPaths>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <qtenvironmentvariables.h>

namespace Environment {

inline auto platformDesktopNames() { return xdgpp::currentDesktop(); }
inline auto platformDataDirs() { return xdgpp::dataDirs(); }

inline bool isGnomeEnvironment() {
  const QString desktop = qgetenv("XDG_CURRENT_DESKTOP");
  const QString session = qgetenv("GDMSESSION");
  return desktop.contains("GNOME", Qt::CaseInsensitive) || session.contains("gnome", Qt::CaseInsensitive);
}

inline bool isWaylandSession() {
  const auto platform = QGuiApplication::platformName();
  return platform == "wayland" || platform == "wayland-egl";
}

inline bool isX11() { return QGuiApplication::platformName() == "xcb"; }

inline bool supportsArbitraryWindowPlacement() { return !isWaylandSession(); }

/**
 * Detects if running in wlroots-based compositor (Hyprland, Sway, etc.)
 */
inline bool isWlrootsCompositor() {
  const QString desktop = qgetenv("XDG_CURRENT_DESKTOP");
  return desktop.contains("Hyprland", Qt::CaseInsensitive) || desktop.contains("sway", Qt::CaseInsensitive) ||
         desktop.contains("river", Qt::CaseInsensitive);
}

static inline bool containsIgnoreCase(const std::vector<std::string> &desktops, std::string_view str) {
  return std::ranges::any_of(desktops, [&](auto &desktop) {
    return std::ranges::equal(desktop, str, [](auto &&a, auto &&b) {
      return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
    });
  });
}

inline bool isCosmicDesktop() { return containsIgnoreCase(platformDesktopNames(), "cosmic"); }
inline bool isNiriCompositor() { return containsIgnoreCase(platformDesktopNames(), "niri"); }
inline bool isHyprlandCompositor() { return containsIgnoreCase(platformDesktopNames(), "Hyprland"); }
inline bool isPlasmaDesktop() { return containsIgnoreCase(platformDesktopNames(), "kde"); }
inline bool isWaylandPlasmaDesktop() { return isWaylandSession() && isPlasmaDesktop(); }
inline bool isGnomeDesktop() { return containsIgnoreCase(platformDesktopNames(), "gnome"); }
inline bool isCinnamonDesktop() {
  // "X-Cinnamon" is the pre-spec value (used by Linux Mint); "Cinnamon" is the registered one.
  return containsIgnoreCase(platformDesktopNames(), "x-cinnamon") ||
         containsIgnoreCase(platformDesktopNames(), "cinnamon");
}
inline bool isMateDesktop() { return containsIgnoreCase(platformDesktopNames(), "mate"); }
inline bool isXfceDesktop() { return containsIgnoreCase(platformDesktopNames(), "xfce"); }

// used mostly to exclude cosmic which's implementation is currently broken
inline bool isLayerShellSupported() {
  return false;
}

inline bool isHudSupported() {
  return true;
}

inline bool isHudDisabled() { return std::getenv("MACROLIGHT_DISABLE_HUD") || !isHudSupported(); }

/**
 * Optional override of the `node` executable to use to spawn the
 * extension manager.
 */
inline std::optional<std::filesystem::path> nodeBinaryOverride() {
  if (auto bin = getenv("MACROLIGHT_NODE_BIN")) return bin;
  return std::nullopt;
}

inline QStringList fallbackIconSearchPaths() {
  QStringList list;
  // Includes XDG_DATA_HOME so unthemed icons like $XDG_DATA_HOME/icons/foo.png resolve.
  auto dirs = xdgpp::commonDataDirs();

  list.reserve(dirs.size() * 2);

  for (const auto &dir : dirs) {
    list << QString::fromStdString((dir / "pixmaps").string());
  }

  for (const auto &dir : dirs) {
    list << QString::fromStdString((dir / "icons").string());
  }
  return list;
}

inline QString updateFeedUrl() {
  if (const char *url = getenv("MACROLIGHT_UPDATE_FEED_URL")) { return url; }
  return {};
}

inline std::optional<std::string> updateVersionOverride() {
  if (const char *version = getenv("MACROLIGHT_UPDATE_FORCE_VERSION")) { return version; }
  return std::nullopt;
}

/**
 * Disables automatic exchange rate refreshes (on backend start and periodic).
 * Rates can still be refreshed manually from the calculator extension.
 */
inline bool isAutoRateRefreshDisabled() { return getenv("MACROLIGHT_DISABLE_AUTO_RATE_REFRESH"); }

/**
 * Gets human-readable environment description
 */
inline QString getEnvironmentDescription() {
  return QStringLiteral("Aqua");
}

inline std::optional<QString> detectAppLauncher() {
  return std::nullopt;
}

} // namespace Environment
