#ifndef CAPACITOR_H
#define CAPACITOR_H
#include "CIRCUIT/BipolarElement.h"

class Capacitor : public BipolarElement {
public:

  Capacitor(const std::string & name, double capacitanceFarads);

   // Symbol
  virtual const std::vector<std::pair<double,double>> & symbol() const override;
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const override;

   // Transforms a current(voltage) function into a voltage(current) function
  virtual std::shared_ptr<const Genfun::AbsFunction> currentFromVoltage(const Genfun::AbsFunction & voltage, double t0) const override final;
  virtual std::shared_ptr<const Genfun::AbsFunction> voltageFromCurrent(const Genfun::AbsFunction & current, double t0) const override final;

  double value() const { return m_capacitanceFarads;}

private:

  double m_capacitanceFarads;
  
};

#endif
