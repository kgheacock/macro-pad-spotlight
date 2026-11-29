#include "services/screenshots/screenshot-service.hpp"

#include "services/screenshots/macos/macos-screenshot-provider.hpp"

ScreenshotService::ScreenshotService(QObject *parent) : QObject(parent) {
  m_provider = new MacosScreenshotProvider(this);
  if (m_provider) {
    connect(m_provider, &AbstractScreenshotProvider::refreshed, this, [this](ScreenshotResult result) {
      m_result = std::move(result);
      m_loading = false;
      emit loadingChanged();
      emit refreshed();
    });
  }
}

void ScreenshotService::refresh() {
  if (!m_provider || m_loading) return;
  m_loading = true;
  emit loadingChanged();
  m_provider->refresh();
}
