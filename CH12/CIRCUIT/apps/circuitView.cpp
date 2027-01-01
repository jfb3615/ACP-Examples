#include "QatPlotWidgets/MultipleViewWindow.h"
#include "QatPlotWidgets/PlotView.h"
#include "QatPlotting/PlotStream.h"
#include "QatPlotting/PlotFunction1D.h"
#include "QatPlotting/RealArg.h"
#include "QatGenericFunctions/Sin.h"
#include "CIRCUIT/Pin.h"
#include "CIRCUIT/Wire.h"
#include "CIRCUIT/CircuitViewer.h"
#include "CIRCUIT/CircuitStepper.h"
#include "CIRCUIT/Resistor.h"
#include "CIRCUIT/Capacitor.h"
#include "CIRCUIT/ACVoltageSource.h"
#include "CIRCUIT/Inductor.h"

#include <QApplication>
#include <complex>
#include <numbers>
using namespace std::numbers;

using Complex=std::complex<double>;

Complex impedance(const Resistor  & R, double frequency) { return {R.value(),0.0}; }
Complex impedance(const Capacitor & C, double frequency) { return {0.0,-1.0/2.0/pi/frequency/C.value()}; }
Complex impedance(const Inductor  & L, double frequency) { return {0.0,2.0*pi*frequency*L.value()}; }



#include <iostream> 
int main(int argc, char ** argv) {

  Pin pinA{0,0},   pinB{200,0},   pinC{400,0},   pinD{600,0};
  Pin pinE{0,300}, pinF{200,300}, pinG{400,300}, pinH{600,300};

  pinE.ground();
  
  Wire W1{"W1"}, W2{"W2"};
  Wire W3{"W3"}, W4{"W4"}, W5{"W5"};

  double phase=0.0;
  double V0{1.0};
  double R{100.0};
  double f{1.0};
  double C{1.0/2.0/std::numbers::pi/f/R};
  double L{2.0*std::numbers::pi*f*R};
  
  
  Resistor         R1{"R1",R},R2{"R2",R};
  Capacitor        C1{"C1",C};
  Inductor         L1{"L1",L};
  ACVoltageSource  AC{"AC", V0, f , phase};

  
  pinA.connect(&R1,0); pinB.connect(&R1,1); 
  pinB.connect(&W1,0); pinC.connect(&W1,1);
  pinC.connect(&W2,0); pinD.connect(&W2,1);
  pinE.connect(&W3,0); pinF.connect(&W3,1);
  pinF.connect(&W4,0), pinG.connect(&W4,1);
  pinG.connect(&W5,0), pinH.connect(&W5,1);

  pinE.connect(&AC,0); pinA.connect(&AC,1);
  pinF.connect(&C1,0); pinB.connect(&C1,1);
  pinG.connect(&L1,0); pinC.connect(&L1,1);
  pinH.connect(&R2,0); pinD.connect(&R2,1);

  Circuit circuit;

  for (Wire * w: {&W1,&W2,&W3,&W4,&W5}) {
    circuit.addWire(w);
  }
  for (Pin * p : {&pinA, &pinB, &pinC, &pinD, &pinE, &pinF, &pinG, &pinH} ) {
    circuit.addPin(p);
  }

  circuit.addElement(&R1);
  circuit.addElement(&R2);
  circuit.addElement(&C1);
  circuit.addElement(&L1);
  circuit.addElement(&AC);

  circuit.createNodes();


  std::cout << "INCIDENCE matrix: " << std::endl;
  std::cout << circuit.getIncidenceMatrix() << std::endl;
  std::cout << "C matrix: " << std::endl;
  std::cout << circuit.getCMatrix() << std::endl;
  
  // View the circuilt:
  int qtArgc = 1;
  char* qtArgv[] = {argv[0], nullptr};
  QApplication application(qtArgc, qtArgv);
  MultipleViewWindow window;
  
  CircuitView viewer(circuit);
  window.add(&viewer,"Layout");

  CircuitStepper stepper(&circuit);
  for (int i=0;i<20000;i++) stepper.step(0.001);

  
  std::vector<PlotView *> plotView;
  std::vector<PlotFunction1D> pVoltage;

  

  for (int i=0;i<circuit.getNumElements();i++) {
    std::string elementName=circuit.getElement(i)->getName();
    double pMin=stepper.getVoltage(i).min(), pMax=stepper.getVoltage(i).max();
    plotView.emplace_back(new PlotView({0.0, 10.0, 1.5*pMin, 1.5*pMax}));
    PlotStream (plotView.back()->titleTextEdit()) << elementName << PlotStream::EndP();
    PlotStream (plotView.back()->xLabelTextEdit()) << "time" << PlotStream::EndP();
    window.add(plotView.back(), elementName);

    pVoltage.emplace_back(stepper.getVoltage(i));
  }
  for (int i=0;i<circuit.getNumElements();i++) {
    plotView[i]->add(&pVoltage[i]);
  }

  viewer.setWindowTitle(QStringLiteral("RLC Circuit"));
  viewer.show();
  window.show();

  Complex Y=1.0/impedance(C1,f)+1.0/impedance(L1,f)+1.0/impedance(R2,f);
  Complex Z0=1.0/Y;
  Complex Z1=impedance(R1,f);
  Complex Z=Z1+Z0;
  Complex z1=Z1/Z;
  Complex z0=Z0/Z;

  // 
  PlotFunction1D::Properties prop;
  prop.pen.setWidth(1.0);
  prop.pen.setColor("red");


  Genfun::Variable    T;
  Genfun::GENFUNCTION SUPPLYCURRENT=V0/abs(Z)*Genfun::Sin()(2.0*pi*f*T+phase-arg(Z)); // Z downstairs.
  PlotFunction1D pSUPPLY{SUPPLYCURRENT,RealArg::Gt(0.0)};
  pSUPPLY.setProperties(prop);



  Genfun::GENFUNCTION VR1=abs(z1)*V0*Genfun::Sin()(2.0*pi*f*T+phase+arg(z1)); // Z1 upstairs.
  Genfun::GENFUNCTION VR2=-abs(z0)*V0*Genfun::Sin()(2.0*pi*f*T+phase+arg(z0)); // z0 upstairs.
  PlotFunction1D pR1{VR1,RealArg::Gt(0.0)};
  PlotFunction1D pR2{VR2,RealArg::Gt(0.0)};
  pR1.setProperties(prop);
  pR2.setProperties(prop);
  
  plotView[0]->add(&pR1);
  plotView[1]->add(&pR2);
  plotView[2]->add(&pR2);
  plotView[3]->add(&pR2);
  plotView[4]->add(&pSUPPLY);
  


  int status=application.exec();
  

}
