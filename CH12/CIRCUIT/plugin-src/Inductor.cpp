#include "CIRCUIT/Inductor.h"

extern "C" Inductor *makeInductor() {
  return new Inductor("Inductor",1.0); // 1 H Inductor.
}

