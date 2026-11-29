#pragma once
#include <QtGlobal>
#include <QGuiApplication>

class QQuickWindow;
class QWindow;
class QQuickItem;

// Native windowing quirks the launcher window needs handled per platform.
namespace LauncherWindowPlatform {

// Raises the drag snap overlay above the menu bar and Dock.
void prepareOverlayWindow(QWindow *window);
bool isPointerPressOn(QQuickItem *item);

inline void grantForeground() {}
inline void suppressHeldKeyReleases() {}
inline bool foregroundLent() { return false; }
inline void cloak(QQuickWindow *) {}
inline void uncloakAfterNextFrame(QQuickWindow *) {}

} // namespace LauncherWindowPlatform
