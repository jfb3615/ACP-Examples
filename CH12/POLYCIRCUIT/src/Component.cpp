#include "Circuit/Component.h"

Component::Component(const std::string& name, std::size_t pinCount) : name_{name},pins_{pinCount,nullptr} { 
}


const std::string& Component::name() const {
  return name_;
}

std::size_t Component::pinCount() const {

  return pin_.size();
}

Pin const* Component::pin(std::size_t index) {
  return pin_.at(index);
}

void Component::connectTerminal(std::size_t index, Pin* pin) {
  pin_.at(index)=pin;
}


const std::vector<std::pair<double,double>> &  Component::symbol() const {
  static std::vector<std::pair<double,double>> mySymbol{{-25.0,-10.0},
							{-25.0,+10.0},
							{+25.0,+10.0},
							{+25.0,-10.0},
							{-25.0, -10.0}};
  return mySymbol;
}

const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & Component::symbolTypeAndNumber() const {
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{POLYLINE,5}};
  return typeAndNumber;
}
