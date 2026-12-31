#include "QatPlotWidgets/PlotView.h"
#include "QatPlotting/PlotStream.h"
#include "QatPlotting/PlotFunction1D.h"
#include "QatGenericFunctions/Sin.h"
#include "QatGenericFunctions/Cos.h"
#include <QApplication>
#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <cstdlib>
#include <iostream>
#include <string>
#include <numbers>
int main (int argc, char * * argv) {
  using namespace Genfun;
  using namespace std::numbers;
  
  // Automatically generated:-------------------------:

  std::string usage= std::string("usage: ") + argv[0]; 
  if (argc!=1) {
    std::cout << usage << std::endl;
  }


  QApplication     app(argc,argv);
  setLightPalette();
  
  QMainWindow window;
  QToolBar *toolBar=window.addToolBar("Tools");
  QAction  *quitAction=toolBar->addAction("Quit");
  
  quitAction->setShortcut(QKeySequence("q"));
  
  QObject::connect(quitAction, &QAction::triggered, &app, &QApplication::quit);

  PlotView view({0.0,10.0,-2.0,2.0});
  window.setCentralWidget(&view);
  
  PlotStream (view.titleTextEdit())  << "integration demo" << PlotStream::EndP();
  PlotStream (view.xLabelTextEdit()) << "x" << PlotStream::EndP();
  PlotStream (view.yLabelTextEdit()) << "f(x), F(x)" << PlotStream::EndP();

  PlotFunction1D pSin{Sin()};
  PlotFunction1D pCos1{-Cos()};
  PlotFunction1D pCos2{Sin().integrate(pi/2.0)};

  PlotFunction1D::Properties prop;
  prop.pen.setWidth(1);
  prop.pen.setColor("red");
  pCos2.setProperties(prop);
  
  view.add(&pSin);
  view.add(&pCos1);
  view.add(&pCos2);
  
  window.show();
  app.exec();
  return 1;
}

