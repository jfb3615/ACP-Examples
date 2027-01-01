#include "CIRCUIT/ACVoltageSource.h"

ACVoltageSource::ACVoltageSource(const std::string & name, double amplitude,
				 double frequency,
				 double phase):
  BipolarElement(name),m_amplitude(amplitude), m_frequency(frequency),m_phase(phase) {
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
const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & ACVoltageSource::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{Component::POLYLINE,2},
									 {Component::POLYLINE,2},
									 {Component::ELLIPSE,1},
									 {Component::CUBIC,2}
  };
  return typeAndNumber;
}



std::shared_ptr<const Genfun::AbsFunction> ACVoltageSource::voltageFromTime() const {
  return F;
}

