#pragma once
#include "command/command-database.hpp"
#include "command/preference.hpp"
#include "services/files-service/file-service.hpp"
#include "builtins/file/file-tools.hpp"
#include "builtins/file/search-files-view-host.hpp"
#include "command/single-view-command-context.hpp"
#include "command/typed-command.hpp"
#include "services/files-service/file-preferences.hpp"
#include "ui/alert/alert.hpp"
#include "utils.hpp"
#include "macrolight.hpp"
#include "services/toast/toast-service.hpp"
#include <QCoreApplication>

class SearchFilesCommand : public BuiltinViewCommand<SearchFilesViewHost> {
  Q_DECLARE_TR_FUNCTIONS(SearchFilesCommand)

  QString id() const override { return "search"; }
  QString name() const override { return tr("Search Files"); }
  QString description() const override { return tr("Search files on your system"); }
  bool isFallback() const override { return true; }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::MagnifyingGlass).setBackgroundTint(SemanticColor::Yellow);
  }
};

class RebuildFileIndexCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(RebuildFileIndexCommand)

  QString id() const override { return "rebuild-index"; }
  QString name() const override { return tr("Rebuild File Index"); }
  QString description() const override {
    return tr("Fully rebuild the file index. Running this manually can be useful if the file search feels "
              "particularly out of date.");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Hammer).setBackgroundTint(SemanticColor::Yellow);
  }

  void execute(CommandController &controller) const override {
    auto alert = new CallbackAlertWidget;
    auto ctx = controller.context();

    alert->setTitle(tr("Are you sure?"));
    alert->setMessage(
        tr("Rebuilding the entire index can be time consuming and CPU intensive, depending on the "
           "number of files present in your home directory."));
    alert->setConfirmText(tr("Reset"), SemanticColor::Red);
    alert->setCallback([ctx](bool confirmed) {
      if (!confirmed) return;

      ctx->services->fileService()->rebuildIndex();
      ctx->services->toastService()->setToast(tr("Index rebuild started..."));
    });
    ctx->navigation->setDialog(alert);
  }
};

template <> struct PreferenceSchema<FilePreferences> {
  Q_DECLARE_TR_FUNCTIONS(FilePreferences)
public:
};

class FileExtension : public TypedCommandRepository<FilePreferences> {
  Q_DECLARE_TR_FUNCTIONS(FileExtension)

  QString id() const override { return "files"; }
  QString displayName() const override { return tr("System files"); }
  QString description() const override { return tr("Integrate with system files"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::MagnifyingGlass).setBackgroundTint(SemanticColor::Yellow);
  }

public:
  void initialized(const FilePreferences &preferences) const override {
  }

  FileExtension() {
    registerCommand<SearchFilesCommand>();

    registerTool({.id = "search",
                  .title = tr("Search Files"),
                  .description = tr("Find files on your computer by name."),
                  .icon = ImageURL::builtin(BuiltinIcon::MagnifyingGlass),
                  .defaultPolicy = AI::ToolPolicy::Allow,
                  .annotations = {.readOnly = true, .openWorld = false},
                  .create = [] {
                    return std::make_unique<SearchFilesTool>(*ServiceRegistry::instance()->fileService());
                  }});
    registerTool({.id = "read",
                  .title = tr("Read File"),
                  .description = tr("Read the content of a text file."),
                  .icon = ImageURL::builtin(BuiltinIcon::BlankDocument),
                  .mcp = false,
                  .create = [] { return std::make_unique<ReadFileTool>(); }});

    // XXX - we don't really need this anymore, as the indexer now executes full sweeps at a given interval
    // This behavior can be easily replicated by simply removing the `.cache/macrolight/file-indexer` directory.
    // registerCommand<RebuildFileIndexCommand>();
  }

  void preferencesChanged(const FilePreferences &preferences) const override {
  }
};
