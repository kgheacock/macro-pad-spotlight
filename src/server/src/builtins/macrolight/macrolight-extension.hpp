#include "command/command-database.hpp"
#include "ui/image/url.hpp"
#include "macrolight.hpp"
#include <QCoreApplication>
#include <qurlquery.h>

class MacroLightExtension : public BuiltinCommandRepository {
  QString id() const override { return "core"; }
  QString displayName() const override { return "MacroLight"; }
  QString description() const override {
    return QCoreApplication::translate("MacroLightExtension", "General MacroLight-related commands.");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::MacroLight).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }

public:
  MacroLightExtension();
};
