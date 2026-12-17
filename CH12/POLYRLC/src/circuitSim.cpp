#include "Circuit/ACVoltageSource.h"
#include "Circuit/Capacitor.h"
#include "Circuit/Circuit.h"
#include "Circuit/CircuitSimulator.h"
#include "Circuit/Inductor.h"
#include "Circuit/Resistor.h"
#include "Circuit/Wire.h"
#include <QApplication>
#include <QRectF>
#include <QTextEdit>
#include <QAction>
#include <QToolBar>
#include <QatGenericFunctions/AbsFunction.h>
#include <QatPlotWidgets/MultipleViewWindow.h>
#include <QatPlotWidgets/PlotView.h>
#include <QatPlotting/PlotStream.h>
#include <QatPlotting/PRectF.h>
#include <QatPlotting/PlotFunction1D.h>
#include <iostream>
#include "CircuitViewer.h"
#include <sys/wait.h>

//
// Test program to lay out and view a simple diagram.
//

// This routine creates a simple circuit with an AC voltage source, two
// resistor, one capacitor and one inductor.

Circuit createCircuit (){
  
  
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
  CircuitElement & resistor1  = model.addElement(std::make_unique<Resistor>("R1", 10.0));
  CircuitElement & resistor2  = model.addElement(std::make_unique<Resistor>("R2", 10.0));
  CircuitElement & capacitor1 = model.addElement(std::make_unique<Capacitor>("C1", 0.1));
  CircuitElement & inductor1 = model.addElement(std::make_unique<Inductor>("L1", 10.0));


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

  return model;
}

#include <errno.h>

int displayCircuit (const Circuit & model) {

  // Create the application:
  int argc=1;
  QApplication application(argc, &program_invocation_short_name);

  // Create a visualizer:
  CircuitView viewer(model);
  viewer.setWindowTitle(QStringLiteral("RLC Circuit"));

  // Interact:
  viewer.show();
  return application.exec();
}

int displayResults( const CircuitSimulator & simulator) {

  // Create the application:
  int argc=1;
  QApplication application(argc, &program_invocation_short_name);
  
  // Prepare application, window, toolbar, quit button & shortcut:
  MultipleViewWindow window;
  window.setWindowTitle(QStringLiteral("RLC Circuit"));
  QToolBar *toolBar=window.addToolBar("Tools");
  QAction  *quitAction=toolBar->addAction("Quit");
  quitAction->setShortcut(QKeySequence("q"));
  QObject::connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);

  // PlotViews and Plots:
  std::vector<std::unique_ptr<PlotView>> pv;
  std::vector<PlotFunction1D>            plots;
  
  // For each independent current...
  for (int i=0;i<simulator.getNumCurrents();i++) {

    // Create a view for the current:
    pv.emplace_back(new PlotView({0.0,0.1,-10,10}));

    // Add it to the window:
    window.add(pv.back().get(),"Current I" + std::to_string(i));

    // Label the view:
    auto sz16=PlotStream::Size(16);
    PlotStream(pv.back()->titleTextEdit())  << sz16  << "Current 0" << PlotStream::EndP();
    PlotStream(pv.back()->xLabelTextEdit()) << sz16  << "time [seconds]" << PlotStream::EndP();
    PlotStream(pv.back()->yLabelTextEdit())  << sz16  << "I [Amperes]"   << PlotStream::EndP();

    // Create a plot for the view:
    plots.emplace_back(*simulator.getCurrent(i));
  }

  // Add the plots to the view:    std::string wLabel=

  for (int i=0;i<simulator.getNumCurrents();i++) pv[i]->add(&plots[i]);
  
  // Interact:
  window.show();
  return application.exec();

}

int main(int argc, char* argv[]) {

  // Create the circuit:
  Circuit model=createCircuit();

  pid_t pid=fork();

  if (pid==0) {
    // Display the circuit in the child process:
    return displayCircuit(model);
  }
  else {
    // Simulate the circuit in the parent process
    CircuitSimulator simulator(model);
    
    // Collect results (blocking):
    int status0 = displayResults(simulator);

    // Wait for the child process to finish:
    int status1;
    wait(&status1);
    return 10*status0+status1;
    
     
  }
  
}
