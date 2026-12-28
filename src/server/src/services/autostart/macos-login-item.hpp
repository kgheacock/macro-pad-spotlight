#pragma once

namespace macrolight::macos {

void registerLoginItemOnce();
bool isLoginItemSupported();
bool isLoginItemEnabled();
void setLoginItemEnabled(bool enabled);

} // namespace macrolight::macos
