#include "Circuit/Resistor.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace circuit {
  
  Resistor::Resistor(const std::string & name, double resistanceOhms)
    : CircuitElement(name, 2), resistanceOhms_(resistanceOhms) {
    if (!std::isfinite(resistanceOhms_) || resistanceOhms_ <= 0.0) {
      throw std::invalid_argument("Resistance must be finite and positive");
    }
  }
    
  double Resistor::resistanceOhms() const  {
    return resistanceOhms_;
  }
  
  std::unique_ptr<const Genfun::AbsFunction> Resistor::currentFromVoltage(Genfun::GENFUNCTION voltage, double) const {
    return std::unique_ptr<const Genfun::AbsFunction>((voltage/resistanceOhms_).clone());
  }
  
  std::unique_ptr<const Genfun::AbsFunction> Resistor::voltageFromCurrent(Genfun::GENFUNCTION current, double) const {
    return std::unique_ptr<const Genfun::AbsFunction>((current*resistanceOhms_).clone());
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
  
  const std::vector<std::pair<CircuitElement::SymbolSegmentType, size_t>> & Resistor::symbolTypeAndNumber() const {
    static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{CircuitElement::POLYLINE,9}};
    return typeAndNumber;
  }
  
  
} // namespace circuit
