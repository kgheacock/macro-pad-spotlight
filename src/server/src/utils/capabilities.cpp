#include "capabilities.hpp"
#include "environment.hpp"
#include "service-registry.hpp"
#include "services/global-shortcuts/global-shortcut-service.hpp"
#include "services/window-material/window-material-manager.hpp"
#include <array>
#include <utility>

bool macosLiquidGlassAvailable();


namespace platform {

static constexpr std::array<std::pair<std::string_view, Capability>, 9> CAPABILITY_NAMES{{
    {"layerShell", Capability::LayerShell},
    {"globalShortcuts", Capability::GlobalShortcuts},
    {"inputServer", Capability::InputServer},
    {"iconThemeSelection", Capability::IconThemeSelection},
    {"clientSideDecorations", Capability::ClientSideDecorations},
    {"liquidGlass", Capability::LiquidGlass},
    {"nativePanels", Capability::NativePanels},
    {"windowMaterial", Capability::WindowMaterial},
    {"customWindowRounding", Capability::CustomWindowRounding},
}};

bool supports(Capability cap) {
  switch (cap) {
  case Capability::LayerShell:
    return Environment::isLayerShellSupported();
  case Capability::GlobalShortcuts: {
    auto *service = ServiceRegistry::instance()->globalShortcuts();
    return service && service->isSupported();
  }
  case Capability::InputServer:
  case Capability::IconThemeSelection:
    return false;
  case Capability::ClientSideDecorations:
    return false;
  case Capability::LiquidGlass:
    return macosLiquidGlassAvailable();
  case Capability::NativePanels:
    return true;
  case Capability::WindowMaterial: {
    return true;
  }
  case Capability::CustomWindowRounding:
    return true;
  }

  return false;
}

bool supports(std::string_view name) {
  for (const auto &[key, cap] : CAPABILITY_NAMES) {
    if (key == name) return supports(cap);
  }

  return false;
}

bool preferItemPopup(std::string_view surface) {
  (void)surface;
  return false;
}

} // namespace platform
