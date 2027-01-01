#ifndef INDUCTOR_H
#define INDUCTOR_H
#include "CIRCUIT/BipolarElement.h"

class Inductor : public BipolarElement {
public:

  Inductor(const std::string & name, double inductanceHenrys);

  // Symbol
  virtual const std::vector<std::pair<double,double>> & symbol() const override;
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const override;

  // Transforms a current(voltage) function into a voltage(current) function
  virtual std::shared_ptr<const Genfun::AbsFunction> currentFromVoltage(const Genfun::AbsFunction & voltage, double t0) const override final;
  virtual std::shared_ptr<const Genfun::AbsFunction> voltageFromCurrent(const Genfun::AbsFunction & current, double t0) const override final;

  double value() const { return m_inductanceHenrys;}

  
private:

  double m_inductanceHenrys;
  
};

#endif
