#include "CIRCUIT/Component.h"
#include <stdexcept>
#include <sstream>
Component::Component(std::string const & name, size_t nTerminals):
  m_name(name),
  m_Pin(nTerminals,nullptr)
{
}

const std::string & Component::getName() const {
  return m_name;
}

size_t Component::getNumTerminals() const{
  return m_Pin.size();
}

const Pin * Component::getPin(size_t iTerminal) const {
  return m_Pin.at(iTerminal);
}

void Component::connect(Pin *pin, size_t terminal) const {
  if (m_Pin.at(terminal)!=nullptr) {
    std::ostringstream stream;
    stream << getName() << " terminal " << terminal << " is already connected to a pin" << std::endl;
    throw std::runtime_error(stream.str());
  }
  m_Pin.at(terminal)=pin;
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
  static std::vector<std::pair<SymbolSegmentType, size_t>> typeAndNumber{{Component::POLYLINE,5}};
  return typeAndNumber;
}

