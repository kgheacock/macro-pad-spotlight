#pragma once
#include <QCoreApplication>
#include <string>
#include "command/preference-schema.hpp"
#include "command/typed-command.hpp"
#include "services/snippet/snippet-service.hpp"
#include "ui/image/url.hpp"
#include "create-snippet-command.hpp"
#include "manage-snippets-command.hpp"

struct SnippetPreferences {
  bool enabled = true;
  bool undo = true;
};

template <> struct PreferenceSchema<SnippetPreferences> {
  Q_DECLARE_TR_FUNCTIONS(SnippetPreferences)
public:
  PreferenceMeta enabled{
      .title = tr("Expansion"),
      .description = tr("Enable automatic snippet expansion when triggers are typed"),
  };
  PreferenceMeta undo{
      .title = tr("Undo"),
      .description = tr("Press backspace immediately after expansion to undo and restore the trigger text"),
  };
};

class SnippetExtension : public TypedCommandRepository<SnippetPreferences> {
  Q_DECLARE_TR_FUNCTIONS(SnippetExtension)
  QString id() const override { return "snippets"; }
  QString displayName() const override { return tr("Snippets"); }
  QString description() const override { return tr("Text expansion and snippet management"); }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Snippets).setBackgroundTint(SemanticColor::Orange);
  }

  void initialized(const SnippetPreferences &preferences) const override;
  void preferencesChanged(const SnippetPreferences &preferences) const override;

public:
  SnippetExtension() {
    registerCommand<CreateSnippetCommand>();
    registerCommand<ManageSnippetsCommand>();
  }
};
