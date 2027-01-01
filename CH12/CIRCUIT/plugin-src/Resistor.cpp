#include "CIRCUIT/Resistor.h"

extern "C" Resistor *makeResistor() {
  return new Resistor("Resistor",1.0); // 1 Ohm resistor.
}

