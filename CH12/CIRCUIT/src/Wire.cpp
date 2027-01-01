#include "CIRCUIT/Wire.h"

Wire::Wire(const std::string & name):Component(name,2) {

}

const std::vector<std::pair<double,double>> &  Wire::symbol() const {
  static std::vector<std::pair<double,double>> mySymbol{{-25.0, 0.0},
							{25.0, 0.0}};
  return mySymbol;
}
const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & Wire::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{Component::POLYLINE,2}};
  return typeAndNumber;
}
