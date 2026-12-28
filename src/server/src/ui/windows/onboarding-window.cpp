#include "ui/windows/onboarding-window.hpp"
#include "ui/views/view-utils.hpp"
#include "ui/bridges/config-bridge.hpp"
#include "ui/qml-dev-loader.hpp"
#include "services/permissions/macos-permission-service.hpp"
#include "ui/qml-engine-scope.hpp"
#include "ui/settings/general-settings-model.hpp"
#include "ui/bridges/global-shortcut-bridge.hpp"
#include "ui/image/image-source.hpp"
#include "ui/bridges/keyboard-bridge.hpp"
#include "ui/bridges/platform-bridge.hpp"
#include "ui/bridges/style-bridge.hpp"
#include "ui/bridges/theme-bridge.hpp"
#include "services/app-service/app-service.hpp"
#include "macrolight.hpp"
#include <QDateTime>
#include <QDebug>
#include <QQmlContext>
#include <QQuickWindow>
#include <filesystem>
#include <glaze/glaze.hpp>

#include "ui/quick/macos-chrome-attached.hpp"
#include "services/autostart/macos-login-item.hpp"

struct OnboardingState {
  int version = 0;
  std::string completedAt;
};

namespace {

constexpr int ONBOARDING_VERSION = 1;

std::filesystem::path stateFilePath() { return Omnicast::stateDir() / "onboarding.json"; }

int completedVersion() {
  OnboardingState state;
  std::string buf;
  if (glz::read_file_json(state, stateFilePath().string(), buf)) return 0;
  return state.version;
}

} // namespace

OnboardingWindow::OnboardingWindow(ApplicationContext &ctx, QObject *parent) : QObject(parent), m_ctx(ctx) {}

bool OnboardingWindow::shouldShow() {
#ifdef ENABLE_ONBOARDING
  return completedVersion() < ONBOARDING_VERSION;
#else
  return false;
#endif
}

bool OnboardingWindow::loginItemSupported() const {
  return macrolight::macos::isLoginItemSupported();
}

void OnboardingWindow::setLoginItemEnabled(bool enabled) {
  macrolight::macos::setLoginItemEnabled(enabled);
  const bool effective = macrolight::macos::isLoginItemEnabled();
  if (effective != m_loginItemEnabled) {
    m_loginItemEnabled = effective;
    emit loginItemEnabledChanged();
  }
}

void OnboardingWindow::finish() {
  markCompleted();
  if (m_window) m_window->hide();
}

void OnboardingWindow::openUrl(const QString &url) { m_ctx.services->appDb()->openTarget(url); }

void OnboardingWindow::show() {
  ensureInitialized();
  if (!m_window) return;

  m_window->show();
  m_window->raise();
  m_window->requestActivate();
  macosActivateApp();
}

void OnboardingWindow::ensureInitialized() {
  if (m_initialized) return;
  m_initialized = true;

  m_configBridge = new ConfigBridge(this);
  m_generalModel = new GeneralSettingsModel(this);

  QmlDevLoader::attach(&m_engine, [this]() { reloadRoot(); });
  QmlEngineScope::set(&m_engine, this);
  QmlEngineScope::set(&m_engine, m_configBridge);

  m_permissions = new MacosPermissionService(this);
  m_loginItemEnabled = macrolight::macos::isLoginItemEnabled();

  loadRoot();
}

void OnboardingWindow::loadRoot() {
  m_engine.load(
      qml::componentUrl(u"OnboardingWindowMacOS")
  );

  auto rootObjects = m_engine.rootObjects();
  if (!rootObjects.isEmpty()) { m_window = qobject_cast<QQuickWindow *>(rootObjects.first()); }

  if (m_window) {
    connect(m_window, &QQuickWindow::visibleChanged, m_permissions,
            [this](bool visible) { m_permissions->setWatching(visible); });
    m_permissions->setWatching(m_window->isVisible());
  }
}

void OnboardingWindow::reloadRoot() {
  const bool wasVisible = m_window && m_window->isVisible();
  const QRect geometry = m_window ? m_window->geometry() : QRect();
  m_window = nullptr;
  const auto roots = m_engine.rootObjects();
  for (auto *root : roots)
    delete root;

  loadRoot();
  if (!wasVisible || !m_window) return;
  m_window->setGeometry(geometry);
  show();
}

void OnboardingWindow::markCompleted() {
  if (m_completed) return;
  m_completed = true;

  const OnboardingState state{
      .version = ONBOARDING_VERSION,
      .completedAt = QDateTime::currentDateTimeUtc().toString(Qt::ISODate).toStdString(),
  };

  std::string buf;
  if (auto const error = glz::write_file_json(state, stateFilePath().string(), buf)) {
    qWarning() << "Failed to write onboarding state file" << stateFilePath().string();
  }
}
