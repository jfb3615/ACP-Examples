#ifndef ELEMENT_H
#define ELEMENT_H
#include "CIRCUIT/Component.h"
#include "CIRCUIT/CircuitFunction.h"
#include <memory>
class Element : public Component {

public:
  
  // Constructor
  Element(const std::string & name, size_t nTerminals);


private:
  
};

#endif
