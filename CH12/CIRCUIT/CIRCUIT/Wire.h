#ifndef WIRE_H
#define WIRE_H
#include "CIRCUIT/Component.h"
class Pin;
class Wire : public Component {


public:

  // Constructor:
  Wire(const std::string & name);

    // Symbol.  These give x and y positions (pixels) of polylines, ellipses, and
  // cubic splines.  Together with the "symbolTypeAndNumber" contain information
  // used to render an image in some system of visualization such as Qt/QImage.
  virtual const std::vector<std::pair<double,double>> & symbol() const;
  
  // Code for symbol drawing.  Type, and number of coords.  Polylines have arbitrary length.
  // Ellipses require two pairs of numbers.  Cubics required three pairs. 
  virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const;


};

#endif
