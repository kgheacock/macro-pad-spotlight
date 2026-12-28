#include "file-chooser.hpp"

#include "macos/mac-file-chooser.hpp"

AbstractFileChooser *createPlatformFileChooser([[maybe_unused]] QObject *parent) {
  return new MacFileChooser(parent);
}
