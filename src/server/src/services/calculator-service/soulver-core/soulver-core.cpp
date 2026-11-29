#include "soulver-core.hpp"
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include <QtConcurrent/qtconcurrentrun.h>
#include <filesystem>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include "common/c-ptr.hpp"


namespace fs = std::filesystem;


extern "C" {
bool soulver_initialize(const char *resourcesPath);
bool soulver_is_initialized(void);
char *soulver_evaluate(const char *expression);
}

SoulverCoreCalculator::SoulverCoreCalculator() {
  m_abi.soulver_initialize = &::soulver_initialize;
  m_abi.soulver_is_initialized = &::soulver_is_initialized;
  m_abi.soulver_evaluate = &::soulver_evaluate;
}

bool SoulverCoreCalculator::isActivatable() const { return true; };

bool SoulverCoreCalculator::start() {
  m_abi.soulver_initialize("");

  auto test = calculate("2+2");
  bool const canCompute = test.has_value() && test.value().result == "4";

  return canCompute;
}


std::expected<AbstractCalculatorBackend::CalculatorResult, AbstractCalculatorBackend::CalculatorError>
SoulverCoreCalculator::compute(const QString &question, const ComputeOptions &opts) {
  const auto fail = [](auto &&reason) { return std::unexpected(CalculatorError{reason}); };
  auto soulverRes = calculate(question);

  if (!soulverRes) return fail(soulverRes.error());
  if (soulverRes.value().type == "none") return fail("Result type is none");

  CalculatorResult result;

  result.question.text = question;
  result.answer.text = soulverRes.value().result;
  result.type = CalculatorAnswerType::NORMAL;

  return result;
};

QFuture<SoulverCoreCalculator::ComputeResult>
SoulverCoreCalculator::asyncCompute(const QString &question, const ComputeOptions &opts) {
  QPromise<ComputeResult> promise;
  promise.addResult(compute(question, opts));
  promise.finish();
  return promise.future();
}

std::expected<SoulverCoreCalculator::SoulverResult, QString>
SoulverCoreCalculator::calculate(const QString &expression) const {
  const CPtr<char> answer(m_abi.soulver_evaluate(expression.toStdString().c_str()));

  if (!answer) {
    qWarning() << "soulver_evaluate returned a null pointer. This suggests soulver crashed or wasn't "
                  "properly initialized.";
    return std::unexpected("Failed to parse json");
  }

  QJsonParseError parseError;
  auto doc = QJsonDocument::fromJson(answer.get(), &parseError);

  if (parseError.error != QJsonParseError::NoError) { return std::unexpected("Failed to parse json"); }

  auto json = doc.object();
  QString const value = json.value("value").toString();
  QString const type = json.value("type").toString();

  SoulverResult result;

  result.result = json.value("value").toString();
  result.type = json.value("type").toString();

  if (json.contains("error")) { result.error = json.value("error").toString(); }

  return result;
}
