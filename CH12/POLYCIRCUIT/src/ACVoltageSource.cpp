#include "Circuit/ACVoltageSource.h"

#include <cmath>
#include <memory>
#include <stdexcept>
#include <utility>
#include <numbers>

ACVoltageSource::ACVoltageSource(const std::string & name, double peakVoltageVolts,
				 double frequencyHertz, double phaseRadians)
  : CircuitElement(name, 2),
    peakVoltageVolts_(peakVoltageVolts),
    frequencyHertz_(frequencyHertz),
    phaseRadians_(phaseRadians),
    F_{(peakVoltageVolts_*Genfun::Sin()(2.0*std::numbers::pi*frequencyHertz_*Genfun::Variable()-phaseRadians_)).clone()}
{
}

double ACVoltageSource::peakVoltageVolts() const  {
  return peakVoltageVolts_;
}

double ACVoltageSource::frequencyHertz() const  {
  return frequencyHertz_;
}

double ACVoltageSource::phaseRadians() const  {
  return phaseRadians_;
}


// voltage for an ideal voltage source is independent of current:
const Genfun::AbsFunction *ACVoltageSource::voltageVsTime() const {
  return F_.get();
}



const std::vector<std::pair<double,double>> &ACVoltageSource::symbol() const {
  static std::vector<std::pair<double,double>> mySymbol{{-25.0, 0.0},
							{-15.0, 0.0},
							{-15.0, 0.0},
							{25.0, 0.0},
							{0.0,0.0},
							{15.0,15.0},
							{-9.0, 0.0},
							{-5.0, -7.0},
							{-2.0, -7.0},
							{0.0, 0.0},
							{2.0, 7.0},
							{5.0, 7.0},
							{9.0, 0.0}};
  return mySymbol;
}
const std::vector<std::pair<CircuitElement::SymbolSegmentType, size_t>> & ACVoltageSource::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{CircuitElement::POLYLINE,2},
									 {CircuitElement::POLYLINE,2},
									 {CircuitElement::ELLIPSE,1},
									 {CircuitElement::CUBIC,2}
  };
  return typeAndNumber;
}


