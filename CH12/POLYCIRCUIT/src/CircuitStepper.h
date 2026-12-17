#pragma once
#include "CircuitIntegrator.h"
// An abstract base class for steppers:

class CircuitStepper {
public:
  
  virtual ~CircuitStepper()=default;
  virtual void step (CircuitIntegrator::CircuitData *data, size_t index )  const =0;

  // 
  size_t pos(double t) {return static_cast<int> (t/stepsize);} 
  
protected:

  double stepsize{0.01};
  
};

