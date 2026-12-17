#include "Circuit/ACVoltageSource.h"
#include "Circuit/Capacitor.h"
#include "Circuit/Circuit.h"
#include "Circuit/Inductor.h"
#include "Circuit/Resistor.h"
#include "Circuit/Wire.h"
#include "Circuit/Path.h"
#include "CircuitViewer.h"

#include <QApplication>

//
// Test program to lay out and view a simple diagram.
// 
int main(int argc, char* argv[]) {

  // Model:
  Circuit model;

  // Pins:
  Pin & pinA = model.addPin({0.0,     0.0});
  Pin & pinB = model.addPin({200.0,   0.0});
  Pin & pinC = model.addPin({400.0,   0.0});
  Pin & pinD = model.addPin({600.0,   0.0});
  Pin & pinE = model.addPin({0.0,     300.0});
  Pin & pinF = model.addPin({200.0,   300.0});
  Pin & pinG = model.addPin({400.0,   300.0});
  Pin & pinH = model.addPin({600.0,   300.0});

  // Elements:
  CircuitElement & source1    = model.addElement(std::make_unique<ACVoltageSource>("V1", 10.0, 50.0));
  CircuitElement & resistor1  = model.addElement(std::make_unique<Resistor>("R1", 100.0));
  CircuitElement & resistor2  = model.addElement(std::make_unique<Resistor>("R2", 200.0));
  CircuitElement & capacitor1 = model.addElement(std::make_unique<Capacitor>("C1", 100e-6));
  CircuitElement & inductor1 = model.addElement(std::make_unique<Inductor>("L1", 10e-3));

  // Wires
  CircuitElement & wire1 = model.addElement(std::make_unique<Wire>("W1"));
  CircuitElement & wire2 = model.addElement(std::make_unique<Wire>("W2"));
  CircuitElement & wire3 = model.addElement(std::make_unique<Wire>("W3"));
  CircuitElement & wire4 = model.addElement(std::make_unique<Wire>("W4"));
  CircuitElement & wire5 = model.addElement(std::make_unique<Wire>("W5"));

  // Connections: wires to pins:
  wire1.connectTerminal(0,pinB); wire1.connectTerminal(1,pinC);
  wire2.connectTerminal(0,pinC); wire2.connectTerminal(1,pinD);
  wire3.connectTerminal(0,pinE); wire3.connectTerminal(1,pinF);
  wire4.connectTerminal(0,pinF); wire4.connectTerminal(1,pinG);
  wire5.connectTerminal(0,pinG); wire5.connectTerminal(1,pinH);

  // Connections::elements to pins:
  source1.connectTerminal(0, pinE);  source1.connectTerminal(1, pinA);
  resistor1.connectTerminal(0, pinA); resistor1.connectTerminal(1, pinB);
  resistor2.connectTerminal(0, pinD); resistor2.connectTerminal(1, pinH);
  capacitor1.connectTerminal(0, pinB); capacitor1.connectTerminal(1, pinF);
  inductor1.connectTerminal(0, pinC); inductor1.connectTerminal(1, pinG);

  PathMonger monger(model);
  size_t N{monger.getNumPaths()};
  size_t M{model.elements().size()};
  std::cout << "Circuit configuration: " << std::endl;
  std::cout << "====================== " << std::endl;
  for (int j=0;j<N;j++) {
    std::cout << " Path " << j << std::endl;
    const auto & p=monger.getPath(j);
    for (int k=0;k<p.distance();k++) {
      const Path::Terminal  & t=p[k];
      if (t.terminal==1) {
	std::cout << t.element->name() << "\t===>" << std::endl;
      }
      else {
	std::cout << "<===\t" << t.element->name() << std::endl;
      }
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
      
    
  
  // View the model:
  int qtArgc = 1;
  char* qtArgv[] = {argv[0], nullptr};
  QApplication application(qtArgc, qtArgv);
  CircuitView viewer(model);
  countLoops(model);
  viewer.setWindowTitle(QStringLiteral("RLC Circuit"));
  viewer.show();
  return application.exec();

}
