#include "services/tray/tray-service.hpp"
#include "services/tray/macos/tray-service-macos.hpp"

QString TrayService::toggleLabel() { return tr("Toggle MacroLight"); }

QString TrayService::aboutLabel() { return tr("About MacroLight"); }

QString TrayService::checkForUpdatesLabel() { return tr("Check for Updates…"); }

QString TrayService::updateAvailableLabel(const QString &tag) { return tr("Update Available: %1").arg(tag); }

QString TrayService::settingsLabel() { return tr("Settings…"); }

QString TrayService::preferencesLabel() { return tr("Preferences…"); }

QString TrayService::quitLabel() { return tr("Quit MacroLight"); }

std::unique_ptr<TrayService> createTrayService() {
  return std::make_unique<TrayServiceMacOS>();
}
