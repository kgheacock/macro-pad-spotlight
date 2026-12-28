#pragma once
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include "numen/numen.hpp"

class NumenCalculatorBackend : public AbstractCalculatorBackend, QObject {
public:
  QString id() const override { return "numen"; }
  QString displayName() const override { return "Numen"; }
  bool isActivatable() const override { return true; }
  ComputeResult compute(const QString &question, const ComputeOptions &opts) override;
  bool start() override;

private:
  numen::Numen m_numen{};
};
