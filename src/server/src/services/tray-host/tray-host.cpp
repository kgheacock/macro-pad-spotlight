#include "services/tray-host/tray-host.hpp"
#include "services/tray-host/dummy-tray-host.hpp"

std::unique_ptr<AbstractTrayHost> createTrayHost() {
  return std::make_unique<DummyTrayHost>();
}
