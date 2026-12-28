#pragma once
#include "command/single-view-command-context.hpp"
#include "builtins/root/root-view-host.hpp"

class RootCommand : public BuiltinViewCommand<RootViewHost> {
  QString id() const override { return "root"; }
  QString name() const override { return ""; }
  ImageURL iconUrl() const override { return ImageURL::builtin(BuiltinIcon::MacroLight); }
  QString navigationTitle() const override { return QString(); }
};
