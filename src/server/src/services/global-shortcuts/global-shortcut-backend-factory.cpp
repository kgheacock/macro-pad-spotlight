#include "services/global-shortcuts/global-shortcut-backend-factory.hpp"
#include "environment.hpp"
#include "services/global-shortcuts/dummy-global-shortcut-backend.hpp"
#include <memory>

#include "services/global-shortcuts/macos-global-shortcut-backend.hpp"

std::unique_ptr<AbstractGlobalShortcutBackend> createGlobalShortcutBackend() {
  return std::make_unique<MacOSGlobalShortcutBackend>();
  return std::make_unique<DummyGlobalShortcutBackend>();
}
