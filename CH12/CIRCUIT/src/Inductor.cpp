#include "CIRCUIT/Inductor.h"
#include "CIRCUIT/Integral.h"
Inductor::Inductor(const std::string & name,double inductanceHenrys):
  BipolarElement(name),m_inductanceHenrys(inductanceHenrys)  {
}


const std::vector<std::pair<double,double>> &Inductor::symbol() const {
  static std::vector<std::pair<double,double>> mySymbol{{-25.0, 0.0},
							{-17.0, 0.0},
							{15.0, 0.0},
							{25.0, 0.0},
							{-17.0, 0.0},
							{-17.0, -18.0},
							{-9.0, -18.0},
							{-9.0, 0.0},
							{-9.0, -18.0},
							{-1.0, -18.0},
							{-1.0, 0.0},
							{-1.0, -18.0},
							{7.0, -18.0},
							{7.0, 0.0},
							{7.0, -18.0},
							{15.0, -18.0},
							{15.0, 0.0}};
  return mySymbol;
}

const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & Inductor::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{Component::POLYLINE,2},
									 {Component::POLYLINE,2},
									 {Component::CUBIC,4} // 4 Segment cubic, 13 pairs for this. 
									 
  };
  return typeAndNumber;
}


// Transforms a current(voltage) function into a voltage(current) function
std::shared_ptr<const Genfun::AbsFunction> Inductor::currentFromVoltage(const Genfun::AbsFunction & voltage, double t0) const {
  return std::shared_ptr<const Genfun::AbsFunction> ((voltage.integrate(0.0)/(-m_inductanceHenrys)).clone());
  //return std::shared_ptr<const Genfun::AbsFunction> ((Genfun::Integral(voltage,t0)/(-m_inductanceHenrys)).clone());
}

std::shared_ptr<const Genfun::AbsFunction> Inductor::voltageFromCurrent(const Genfun::AbsFunction & current, double t0) const {
  return std::shared_ptr<const Genfun::AbsFunction> ((current.prime()*(-m_inductanceHenrys)).clone());
}


