#pragma once
#include "abstract-desktop-notification-client.hpp"
#include <memory>
#include "macos/macos-notification-client.hpp"

class DesktopNotificationClient {
public:
  AbstractDesktopNotificationClient *provider() const { return m_client.get(); }
  DesktopNotificationClient() {
    m_client = std::make_unique<MacosNotificationClient>();
  }

private:
  std::unique_ptr<AbstractDesktopNotificationClient> m_client;
};
