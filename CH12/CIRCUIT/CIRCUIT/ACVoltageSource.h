#ifndef ACVOLTAGESOURCE_H
#define ACVOLTAGESOURCE_H
#include "CIRCUIT/BipolarElement.h"
#include "QatGenericFunctions/Sin.h"
#include "QatGenericFunctions/Variable.h"
class ACVoltageSource : public BipolarElement {
public:

  // frequency is *not* angular frequency:
  ACVoltageSource(const std::string & name, double amplitude, double frequency, double phase );

   // Symbol
  virtual const std::vector<std::pair<double,double>> & symbol() const override;
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const override;

  
  virtual std::shared_ptr<const Genfun::AbsFunction> voltageFromTime() const override final;

private:
  // Negative sign in the function because we provide the voltage *drop*
  const double m_amplitude;
  const double m_frequency;
  const double m_phase;
  std::shared_ptr<const Genfun::AbsFunction> F{((-m_amplitude*Genfun::Sin()(2.0*std::numbers::pi*m_frequency*Genfun::Variable()+m_phase)).clone())};


};

#endif
