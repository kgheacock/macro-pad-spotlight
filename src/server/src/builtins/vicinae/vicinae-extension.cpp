#include "vicinae-extension.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "command/command-controller.hpp"
#include "ui/settings/settings-controller.hpp"
#include "services/script-command/script-command-service.hpp"
#include "builtins/vicinae/list-installed-extensions-command.hpp"
#include "builtins/vicinae/oauth-token-store-view-host.hpp"
#include "builtins/vicinae/report-bug-command.hpp"
#include "builtins/vicinae/builtin-icons-view-host.hpp"
#include "navigation-controller.hpp"
#include "config/config.hpp"
#include "builtins/vicinae/config-tools.hpp"
#include "builtins/vicinae/theme-tools.hpp"
#include "service-registry.hpp"
#include "builtins/vicinae/local-storage-view-host.hpp"
#include "refresh-apps-command.hpp"
#include "configure-fallback-command.hpp"
#include "builtins/vicinae/search-emoji-command.hpp"
#include "builtins/vicinae/search-tray-command.hpp"
#include "builtins/vicinae/search-menu-bar-command.hpp"
#include "theme/colors.hpp"
#include "ui/image/url.hpp"
#include "command/builtin-url-command.hpp"
#include "command/single-view-command-context.hpp"
#include "vicinae.hpp"
#include <QCoreApplication>
#include <qurlquery.h>

class OpenVicinaeConfig : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(OpenVicinaeConfig)

  QString id() const override { return "open-config-file"; }
  QString name() const override { return tr("Open Config File"); }
  QString description() const override { return tr("Open the main MacroLight configuration file"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Pencil).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }

  void execute(CommandController &controller) const override {
    auto ctx = controller.context();
    ctx->services->appDb()->openTarget(QString::fromStdString(ctx->services->config()->path().string()));
    ctx->navigation->closeWindow();
    ctx->navigation->clearSearchText();
  }
};

class ShowLogs : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(OpenVicinaeConfig)

  QString id() const override { return "show-logs"; }
  QString name() const override { return tr("Show Log File"); }
  QString description() const override { return tr("Open the MacroLight log file in your file browser"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Paragraph).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }

  void execute(CommandController &controller) const override {
    auto ctx = controller.context();
    ctx->services->appDb()->showInFileBrowser(Omnicast::stateDir() / "macrolight.log", true);
    ctx->navigation->closeWindow();
  }
};

class OpenDefaultVicinaeConfig : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(OpenDefaultVicinaeConfig)

  QString id() const override { return "open-default-config"; }
  QString name() const override { return tr("Open Default Config File"); }
  QString description() const override { return tr("Open the default MacroLight configuration file"); }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Pencil).setBackgroundTint(SemanticColor::Accent);
  }

  void execute(CommandController &controller) const override {
    auto ctx = controller.context();
    auto toast = ctx->services->toastService();
    auto path = Omnicast::runtimeDir() / "default-config.jsonc";

    QFile::remove(path);

    QFile file(path);
    auto configFile = QFile(":config.jsonc");

    if (!file.open(QIODevice::WriteOnly)) {
      toast->failure(tr("Failed to open temporary file"));
      return;
    }

    if (!configFile.open(QIODevice::ReadOnly)) {
      toast->failure(tr("Failed to open default config file"));
      return;
    }

    file.write(configFile.readAll());
    file.flush();
    file.setPermissions(QFileDevice::ReadOwner);
    ctx->services->appDb()->openTarget(file.fileName());
    ctx->navigation->closeWindow();
    ctx->navigation->clearSearchText();
  }
};

class OpenSettingsCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(OpenSettingsCommand)

  QString id() const override { return "settings"; }
  QString name() const override { return tr("Open MacroLight Settings"); }
  QString description() const override {
    return tr("Open the MacroLight settings window, which is an independent floating window.");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::Cog).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }
  std::vector<QString> keywords() const override { return {"preferences"}; }

  void execute(CommandController &controller) const override {
    auto ctx = controller.context();

    ctx->navigation->closeWindow();
    ctx->settings->openWindow();
  }
};

class ReloadScriptDirectoriesCommand : public BuiltinCallbackCommand {
  Q_DECLARE_TR_FUNCTIONS(ReloadScriptDirectoriesCommand)

  QString id() const override { return "reload-scripts"; }
  QString name() const override { return tr("Reload Script Directories"); }
  QString description() const override { return tr("Reload script directories"); }
  ImageURL iconUrl() const override {
    return ImageURL(BuiltinIcon::Code).setBackgroundTint(Omnicast::ACCENT_COLOR);
  }

  void execute(CommandController &controller) const override {
    auto ctx = controller.context();

    ctx->services->scriptDb()->triggerScan();
    ctx->services->toastService()->success(tr("New scan triggered, index will update shortly"));
  }
};

class OAuthTokenStoreCommand : public BuiltinViewCommand<OAuthTokenStoreViewHost> {
  Q_DECLARE_TR_FUNCTIONS(OAuthTokenStoreCommand)

  QString id() const override { return "oauth-token-store"; }
  QString name() const override { return tr("Manage OAuth Token Sets"); }
  QString description() const override {
    return tr("Manage OAuth token sets that have been saved by extensions providing OAuth integrations.");
  }
  bool isDefaultDisabled() const override { return true; }
  ImageURL iconUrl() const override {
    auto icon = ImageURL::builtin(BuiltinIcon::Key);
    icon.setBackgroundTint(Omnicast::ACCENT_COLOR);
    return icon;
  }
};

class IconBrowserCommand : public BuiltinViewCommand<BuiltinIconsViewHost> {
  Q_DECLARE_TR_FUNCTIONS(IconBrowserCommand)

  QString id() const override { return "search-builtin-icons"; }
  QString name() const override { return tr("Search Builtin Icons"); }
  QString description() const override { return tr("Search MacroLight builtin set of icons"); }
  bool isDefaultDisabled() const override { return true; }
  ImageURL iconUrl() const override {
    ImageURL icon{BuiltinIcon::Box};
    icon.setBackgroundTint(Omnicast::ACCENT_COLOR);
    return icon;
  }
};

class InspectLocalStorage : public BuiltinViewCommand<LocalStorageViewHost> {
  Q_DECLARE_TR_FUNCTIONS(InspectLocalStorage)

  QString id() const override { return "inspect-local-storage"; }
  QString name() const override { return tr("Inspect Local Storage"); }
  bool isDefaultDisabled() const override { return true; }
  QString description() const override {
    return tr("Browse data stored in MacroLight's local storage. This includes data stored for builtin "
              "extensions as well as third-party extensions making use of the LocalStorage API.");
  }
  ImageURL iconUrl() const override {
    auto icon = ImageURL::builtin(BuiltinIcon::Coin);
    icon.setBackgroundTint(Omnicast::ACCENT_COLOR);
    return icon;
  }
};

VicinaeExtension::VicinaeExtension() {
  registerCommand<RefreshAppsCommand>();
  registerCommand<ManageFallbackCommand>();
  registerCommand<SearchEmojiCommand>();
  registerCommand<SearchMenuBarCommand>();
  registerCommand<ReportVicinaeBugCommand>();
  registerCommand<OpenSettingsCommand>();
  registerCommand<VicinaeListInstalledExtensionsCommand>();
  registerCommand<OpenVicinaeConfig>();
  registerCommand<OpenDefaultVicinaeConfig>();
  registerCommand<ReloadScriptDirectoriesCommand>();
  registerCommand<ShowLogs>();

  registerTool(
      {.id = "read_config",
       .title = QCoreApplication::translate("VicinaeExtension", "Read Configuration"),
       .description = QCoreApplication::translate("VicinaeExtension",
                                                  "Read the default and current MacroLight configuration."),
       .icon = ImageURL::builtin(BuiltinIcon::Cog),
       .defaultPolicy = AI::ToolPolicy::Allow,
       .annotations = {.readOnly = true, .openWorld = false},
       .create = [] { return std::make_unique<ReadConfigTool>(*ServiceRegistry::instance()->config()); }});
  registerTool(
      {.id = "write_config",
       .title = QCoreApplication::translate("VicinaeExtension", "Change Configuration"),
       .description = QCoreApplication::translate("VicinaeExtension", "Change your MacroLight configuration."),
       .icon = ImageURL::builtin(BuiltinIcon::Cog),
       .annotations = {.destructive = true, .openWorld = false},
       .create = [] { return std::make_unique<WriteConfigTool>(*ServiceRegistry::instance()->config()); }});
  registerTool(
      {.id = "read_themes",
       .title = QCoreApplication::translate("VicinaeExtension", "Read Themes"),
       .description = QCoreApplication::translate("VicinaeExtension",
                                                  "List installed themes and read the theme file format."),
       .icon = ImageURL::builtin(BuiltinIcon::Brush),
       .defaultPolicy = AI::ToolPolicy::Allow,
       .annotations = {.readOnly = true, .openWorld = false},
       .create = [] { return std::make_unique<ReadThemesTool>(*ServiceRegistry::instance()->config()); }});
  registerTool({.id = "write_theme",
                .title = QCoreApplication::translate("VicinaeExtension", "Write Theme"),
                .description = QCoreApplication::translate(
                    "VicinaeExtension", "Create your own themes. Asks before replacing an existing one."),
                .icon = ImageURL::builtin(BuiltinIcon::Brush),
                .defaultPolicy = AI::ToolPolicy::Allow,
                .annotations = {.destructive = true, .openWorld = false},
                .create = [] { return std::make_unique<WriteThemeTool>(); }});
  registerTool(
      {.id = "set_theme",
       .title = QCoreApplication::translate("VicinaeExtension", "Set Theme"),
       .description = QCoreApplication::translate("VicinaeExtension", "Switch the active theme."),
       .icon = ImageURL::builtin(BuiltinIcon::Brush),
       .defaultPolicy = AI::ToolPolicy::Allow,
       .annotations = {.destructive = false, .idempotent = true, .openWorld = false},
       .create = [] { return std::make_unique<SetThemeTool>(*ServiceRegistry::instance()->config()); }});

  // disabled by default
  registerCommand<IconBrowserCommand>();
  registerCommand<OAuthTokenStoreCommand>();
  registerCommand<InspectLocalStorage>();
}
