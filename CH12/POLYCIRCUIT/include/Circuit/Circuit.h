#pragma once

#include "Circuit/CircuitElement.h"
#include "Circuit/Pin.h"

#include <memory>
#include <vector>

  
class Circuit {
public:
  Circuit() = default;
  
  // Copy and assign are turned off.  Move operations allowed:
  Circuit(const Circuit&) = delete;
  Circuit& operator=(const Circuit&) = delete;
  Circuit(Circuit&&)  = default;
  Circuit& operator=(Circuit&&)  = default;
  
  // Add connection pin to the circuit
  Pin& addPin(Point position = {});
  
  // Add an element to the circuit. Circuit owns element. 
  CircuitElement& addElement(std::unique_ptr<CircuitElement> element);
  
  // Access to pins:
  const std::vector<std::unique_ptr<Pin>>& pins() const ;
  
  // Access to pins:
  const std::vector<std::unique_ptr<CircuitElement>>& elements() const ;

  
private:
  std::vector<std::unique_ptr<Pin>> pins_;
  std::vector<std::unique_ptr<CircuitElement>> elements_;
  Pin::Id nextPinId_{};
};

// Utilities:
size_t countLoops(const Circuit & model);


