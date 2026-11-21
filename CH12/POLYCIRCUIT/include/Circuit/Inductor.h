#pragma once

#include "Circuit/CircuitElement.h"

#include <string>

namespace circuit {

class Inductor final : public CircuitElement {
public:

  // Constructor
  Inductor(const std::string & name, double inductanceHenrys);

  // Get the inductance:
  double inductanceHenrys() const ;

  // Current-voltage characteristics
  std::unique_ptr<const Genfun::AbsFunction> currentFromVoltage(Genfun::GENFUNCTION V, double I0 = 0.0) const override;
  std::unique_ptr<const Genfun::AbsFunction> voltageFromCurrent(Genfun::GENFUNCTION I, double V0 = 0.0) const override;

  // Symbol
  virtual const std::vector<std::pair<double,double>> &  symbol() const override;
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const override;

  
private:
  
    double inductanceHenrys_;
};

} // namespace circuit
