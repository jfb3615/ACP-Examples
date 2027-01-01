#include "QatPlotWidgets/PlotView.h"
#include "QatPlotWidgets/setLightPalette.h"
#include "QatPlotting/PlotStream.h"
#include "QatPlotting/PlotKey.h"
#include "QatPlotting/PlotFunction1D.h"
#include "QatGenericFunctions/Sin.h"
#include "QatGenericFunctions/Variable.h"
#include <QApplication>
#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <cstdlib>
#include <iostream>
#include <string>
#include "CIRCUIT/BipolarElement.h"
#include <libgen.h>
#include <dlfcn.h>

BipolarElement *getElement (const std::string & elementName, const std::string & dso) {
  
  // In the dso, the name of the function is also encoded with
  // the name of the animal:  eg makeSloth()
  std::string createFunctionName = std::string("make")+elementName;
  
  //
  // Loads the library:
  //
  void *handle = dlopen(dso.c_str(),RTLD_NOW);
  if (!handle) {
    std::cout << dlerror() << std::endl;
    return nullptr;
  }
  //
  // Gets the function which creates the circuit element
  //
  void *f = dlsym(handle,createFunctionName.c_str());
  if (!f) {
    std::cerr << dlerror() << std::endl;
    return nullptr;
  }
  
  typedef void * (*CreationMethod) ();
  CreationMethod F = (CreationMethod) f;
  
  //
  // Invoke the creation function, collect the animal.  
  //
  return (BipolarElement *) F();
}



int main (int argc, char * * argv) {

  // One single argument needed, the name of the circuit element to display.
  std::string usage= std::string("usage: ") + argv[0] + " [Capacitor][Resistor][Inductor][Extension]" ; 
  if (argc!=2) {
    std::cout << usage << std::endl;
  }


 // We have arranged for the name of the dynamic shared
  // object (dso) to be encoded with the name of the circuit
  // element.  Search the "plugin-src" directory next to the
  // directory of the executable to locate this:

  std::string path=dirname(argv[0])+std::string("/../plugin-src/");

  std::string elementName=argv[1];
  std::string dsoName=path+"lib"+elementName+".so";
  
  BipolarElement * element = getElement(elementName, dsoName);
  if (!element) {
    std::cerr << "Error creating element " << argv[0] << std::endl;
    return -1;
  }
  
  // The usual overheads of setting up a PlotView in a Window:=================== //
  QApplication     app(argc,argv);                                                //
  setLightPalette();                                                              //
                                                                                  //
  QMainWindow window;                                                             //  
  QToolBar *toolBar=window.addToolBar("Tools");                                   //
  QAction  *quitAction=toolBar->addAction("Quit");                                //
                                                                                  //
  quitAction->setShortcut(QKeySequence("q"));                                     //
  QObject::connect(quitAction, &QAction::triggered, &app, &QApplication::quit);   //
                                                                                  //
  PlotView view({0.0, 12.0, -2.0, 2.0});                                          //
  window.setCentralWidget(&view);                                                 //
  //------------------------------------------------------------------------------//


  // Get the current from the voltages and make plots:
  using namespace Genfun;
  Variable    T;
  const double ω{1.0};
  GENFUNCTION I=Sin()(ω*T);
  std::shared_ptr<const AbsFunction>  VPtr=element->voltageFromCurrent(I,0.0);

  PlotFunction1D pV{I};
  PlotFunction1D pI{*VPtr};

  // PlotFormatting:
  {
    PlotFunction1D::Properties prop;
    prop.pen.setWidth(3);
    prop.pen.setColor("blue");
    pV.setProperties(prop);
    prop.pen.setStyle(Qt::DotLine);
    prop.pen.setColor("red");
    pI.setProperties(prop);
  }

  // Plots --> View
  view.add(&pV);
  view.add(&pI);
  
  // Label the Plots:
  auto sz16=PlotStream::Size(16);
  PlotStream(view.titleTextEdit())  << sz16 << element->getName()   << PlotStream::EndP();
  PlotStream(view.xLabelTextEdit()) << sz16 << "time [S]"        << PlotStream::EndP();
  PlotStream(view.yLabelTextEdit()) << sz16 << "Response"        << PlotStream::EndP();

  // Add a key to the plot:
  PlotKey key(9,1.8);
  key.add(&pV, "Voltage");
  key.add(&pI, "Current");
  view.add(&key);

  // Interact:
  window.show();
  return app.exec();

}

