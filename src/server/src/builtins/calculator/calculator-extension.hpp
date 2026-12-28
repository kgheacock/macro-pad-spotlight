#pragma once
#include <QCoreApplication>
#include "builtins/calculator/calc-history-view-host.hpp"
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include "services/calculator-service/calculator-service.hpp"
#include "command/command-database.hpp"
#include "ui/image/url.hpp"
#include "command/preference-schema.hpp"
#include "command/typed-command.hpp"
#include "services/toast/toast-service.hpp"
#include "service-registry.hpp"
#include "command/single-view-command-context.hpp"
#include "macrolight.hpp"
#include <qfuturewatcher.h>

class CalculatorHistoryCommand : public BuiltinViewCommand<CalcHistoryViewHost> {
  Q_DECLARE_TR_FUNCTIONS(CalculatorHistoryCommand)
  QString id() const override { return "history"; }
  QString name() const override { return tr("Calculator history"); }
  QString description() const override {
    return tr("Browse past calculations. You need to copy the result of a calculation for it to be saved "
              "in history.");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::PlusMinusDivideMultiply).setBackgroundTint(SemanticColor::Blue);
  }
};

struct CalculatorPreferences {
  std::string backend = "numen";
};

template <> struct PreferenceSchema<CalculatorPreferences> {
  Q_DECLARE_TR_FUNCTIONS(CalculatorPreferences)
public:
  PreferenceMeta backend{
      .title = tr("Calculator Backend"),
      .description = tr("Which backend to use to perform calculations"),
      .options =
          [] {
            std::vector<Preference::DropdownData::Option> options;
            for (const auto &backend : ServiceRegistry::instance()->calculatorService()->backends()) {
              options.emplace_back(Preference::DropdownData::Option{backend->displayName(), backend->id()});
            }
            return options;
          },
  };
};

class CalculatorExtension : public TypedCommandRepository<CalculatorPreferences> {
  Q_DECLARE_TR_FUNCTIONS(CalculatorExtension)

public:
  QString id() const override { return "calculator"; }
  QString displayName() const override { return tr("Calculator"); }
  QString description() const override {
    return tr("Do maths, convert units or search past calculations...");
  }
  ImageURL iconUrl() const override {
    return ImageURL::builtin(BuiltinIcon::PlusMinusDivideMultiply).setBackgroundTint(SemanticColor::Blue);
  }

  CalculatorExtension() {
    registerCommand<CalculatorHistoryCommand>();
  }

  void preferencesChanged(const CalculatorPreferences &preferences) const override {
    auto calc = ServiceRegistry::instance()->calculatorService();

    // make sure we always have a backend running
    if (!calc->setBackend(QString::fromStdString(preferences.backend)) && !calc->backend()) {
      calc->startFirstHealthy();
    }
  }
};
