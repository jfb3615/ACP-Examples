#include "CIRCUIT/Capacitor.h"
#include "CIRCUIT/Integral.h"
Capacitor::Capacitor(const std::string & name,double capacitanceFarads):
  BipolarElement(name),m_capacitanceFarads(capacitanceFarads) {
}


const std::vector<std::pair<double,double>> &  Capacitor::symbol() const {
  static std::vector<std::pair<double,double>> mySymbol{{-25.0, 0.0},
							{-5.0, 0.0},
							{-5.0, -12.0},
							{-5.0, 12.0},
							{5.0, -12.0},
							{5.0, 12.0},
							{5.0, 0.0},
							{25.0,0.0}};
  
  return mySymbol;
}

const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & Capacitor::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{Component::POLYLINE,2},
									 {Component::POLYLINE,2},
									 {Component::POLYLINE,2},
									 {Component::POLYLINE,2}
  };
  return typeAndNumber;
}



// Transforms a current(voltage) function into a voltage(current) function
std::shared_ptr<const Genfun::AbsFunction> Capacitor::currentFromVoltage(const Genfun::AbsFunction & voltage, double t0) const {
  return std::shared_ptr<const Genfun::AbsFunction> ((voltage.prime()*m_capacitanceFarads).clone());
}

std::shared_ptr<const Genfun::AbsFunction> Capacitor::voltageFromCurrent(const Genfun::AbsFunction & current, double t0) const {
  return std::shared_ptr<const Genfun::AbsFunction> (Genfun::Integral(current/m_capacitanceFarads,t0).clone());
}


