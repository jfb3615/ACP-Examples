#pragma once

#include "Circuit/Pin.h"
#include <vector>
#include <string>
class Component {

public:

  // Constructor:
  Component(const std::string& name, std::size_t terminalCount);

  // Get the name:
  const std::string& name() const;

  // How many terminals?
  std::size_t pinCount() const;
  
  // Access to the terminal?
  Pin const* pin(std::size_t index) const;
  
  // Connect component to a pin.
  void connectPin(std::size_t index, Pin* pin);

 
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

  std::string       name_; // Name of the component  
  std::vector<Pin*> pin_;  // List of pins connected to the component.
  


};

