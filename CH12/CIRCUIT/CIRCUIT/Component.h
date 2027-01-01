#ifndef COMPONENT_H
#define COMPONENT_H
#include "CIRCUIT/Pin.h"
#include <string>
class Node;
class Component {

public:

  // Constructor:
  Component(std::string const & name, size_t nTerminals);

  // Get the name:
  const std::string & getName() const;

  // .. the number of terminals
  size_t getNumTerminals() const;

  // .. the pin connected to one of the terminals:
  const Pin * getPin(size_t iTerminal) const;

  //------------------------------------------------------------------------------
  // The following is for decoding the way in which the circuit symbol is rendered:
  //------------------------------------------------------------------------------
  
  // Code for symbol drawing
  enum SymbolSegmentType { POLYLINE, ELLIPSE, CUBIC};
  
  // Symbol.  These give x and y positions (pixels) of polylines, ellipses, and
  // cubic splines.  Together with the "symbolTypeAndNumber" contain information
  // used to render an image in some system of visualization such as Qt/QImage.
  virtual const std::vector<std::pair<double,double>> & symbol() const;
  
  // Code for symbol drawing.  Type, and number of coords.  Polylines have arbitrary length.
  // Ellipses require two pairs of numbers.  Cubics required three pairs. 
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const;

private:

  // Connect a terminal of this component to a pin:
  void connect(Pin* pin, size_t terminal) const;
  
  std::string m_name;
  mutable std::vector<Pin *> m_Pin;

  friend class Pin;
};

#endif
