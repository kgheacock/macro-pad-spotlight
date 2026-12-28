#include "layout-resolver.hpp"

#include "keyboard-macos.hpp"

namespace Keyboard {

std::unique_ptr<LayoutResolver> createLayoutResolver() {
  return std::make_unique<MacosLayoutResolver>();
  return nullptr;
}

} // namespace Keyboard
