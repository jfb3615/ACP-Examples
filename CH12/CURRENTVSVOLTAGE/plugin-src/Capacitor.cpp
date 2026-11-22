#include "Circuit/Capacitor.h"

extern "C" Capacitor *makeCapacitor() {
  return new Capacitor("Capacitor",1.0); // 1 F capacitor.
}

