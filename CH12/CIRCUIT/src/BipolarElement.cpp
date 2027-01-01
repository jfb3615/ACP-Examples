#include "CIRCUIT/BipolarElement.h"

BipolarElement::BipolarElement(const std::string & name):
  Element(name,2) {}


// Transforms a current(voltage) function into a voltage(current) function
std::shared_ptr<const Genfun::AbsFunction> BipolarElement::currentFromVoltage(const Genfun::AbsFunction & voltage, double t0) const {return {};}
std::shared_ptr<const Genfun::AbsFunction> BipolarElement::voltageFromCurrent(const Genfun::AbsFunction & current, double t0) const {return {};}

std::shared_ptr<const Genfun::AbsFunction> BipolarElement::voltageFromTime() const {
  return {};
}

std::shared_ptr<const Genfun::AbsFunction> BipolarElement::currentFromTime() const {
  return {};
}
