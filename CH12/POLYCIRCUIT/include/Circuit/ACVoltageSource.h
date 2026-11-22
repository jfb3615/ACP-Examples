#pragma once

#include "Circuit/CircuitElement.h"
#include "QatGenericFunctions/Variable.h"
#include "QatGenericFunctions/Sin.h"
#include <string>

class ACVoltageSource final : public CircuitElement {
public:

  //Constructor:
  ACVoltageSource(const std::string & name, double peakVoltageVolts=1.0,double frequencyHertz=1.0, double phaseRadians = 0.0);

  // Get amplitude:
  double peakVoltageVolts() const ;

  // Get Frequency:
  double frequencyHertz() const ;

  // Get phase:
  double phaseRadians() const ;

  // voltage for an ideal voltage source is independent of current:
  virtual const Genfun::AbsFunction *voltageVsTime() const override;

  // Symbol
  virtual const std::vector<std::pair<double,double>> &  symbol() const override;
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const override;

  
private:

  double peakVoltageVolts_{1.0};
  double frequencyHertz_{1.0};
  double phaseRadians_{0.0};
  std::unique_ptr<Genfun::AbsFunction> F_;

};

