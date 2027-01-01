#include "CIRCUIT/Resistor.h"
Resistor::Resistor(const std::string & name, double resistanceOhms):
  BipolarElement(name),m_resistanceOhms(resistanceOhms) {
}
const std::vector<std::pair<double,double>> &  Resistor::symbol() const {
  static std::vector<std::pair<double,double>> mySymbol{{-25.0, 0.0},
							{-17.0, 0.0},
							{-12.0, -9.0},
							{-6.0, 9.0},
							{0.0, -9.0},
							{6.0, 9.0},
							{12.0, -9.0},
							{17.0, 0.0},
							{25.0, 0.0}};
  return mySymbol;
}

const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & Resistor::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{Component::POLYLINE,9}};
  return typeAndNumber;
}



  // Transforms a current(voltage) function into a voltage(current) function
std::shared_ptr<const Genfun::AbsFunction> Resistor::currentFromVoltage(const Genfun::AbsFunction & voltage, double ) const {
  return std::shared_ptr<const Genfun::AbsFunction> ((voltage/m_resistanceOhms).clone());
}

std::shared_ptr<const Genfun::AbsFunction> Resistor::voltageFromCurrent(const Genfun::AbsFunction & current, double ) const {
  return std::shared_ptr<const Genfun::AbsFunction> ((current*m_resistanceOhms).clone());
}

