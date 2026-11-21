#include "Circuit/Capacitor.h"
#include "Circuit/Integral.h"
//#include "ConstitutiveFunction.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace circuit {

  Capacitor::Capacitor(const std::string & name, double capacitanceFarads)
    : CircuitElement(name,2), capacitanceFarads_(capacitanceFarads) {
    if (!std::isfinite(capacitanceFarads_) || capacitanceFarads_ <= 0.0) {
      throw std::invalid_argument("Capacitance must be finite and positive");
    }
  }
  
  
  double Capacitor::capacitanceFarads() const  {
    return capacitanceFarads_;
  }
  
  std::unique_ptr<const Genfun::AbsFunction> Capacitor::currentFromVoltage(Genfun::GENFUNCTION voltage, double) const {
    return std::unique_ptr<const Genfun::AbsFunction> ((voltage.prime()*capacitanceFarads_).clone());
  }
  
  std::unique_ptr<const Genfun::AbsFunction> Capacitor::voltageFromCurrent(Genfun::GENFUNCTION current, double initialVoltage) const {
    return std::make_unique<const Genfun::Integral>(current/capacitanceFarads_,initialVoltage);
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
  
  const std::vector<std::pair<CircuitElement::SymbolSegmentType, size_t>> & Capacitor::symbolTypeAndNumber() const {
    static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{CircuitElement::POLYLINE,2},
									   {CircuitElement::POLYLINE,2},
									   {CircuitElement::POLYLINE,2},
									   {CircuitElement::POLYLINE,2}
    };
    return typeAndNumber;
  }
  
} // namespace circuit
