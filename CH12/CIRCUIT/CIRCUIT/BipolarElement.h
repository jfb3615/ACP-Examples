#ifndef BIPOLARELEMENT_H
#define BIPOLARELEMENT_H
#include "CIRCUIT/Element.h"
#include <memory>
#include "QatGenericFunctions/AbsFunction.h"
class BipolarElement : public Element {

public:
  
  // Constructor
  BipolarElement(const std::string & name);

  
  // Transforms a current(voltage) function into a voltage(current) function
  virtual std::shared_ptr<const Genfun::AbsFunction> currentFromVoltage(const Genfun::AbsFunction & voltage, double t0) const;
  virtual std::shared_ptr<const Genfun::AbsFunction> voltageFromCurrent(const Genfun::AbsFunction & current, double t0) const;

  virtual std::shared_ptr<const Genfun::AbsFunction> voltageFromTime() const;
  virtual std::shared_ptr<const Genfun::AbsFunction> currentFromTime() const;
  

private:
  
  
};

#endif
