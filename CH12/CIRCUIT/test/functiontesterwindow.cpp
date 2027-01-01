#include "functiontesterwindow.h"
#include "ui_functiontesterwindow.h"
#include "QatPlotting/PlotStream.h"
#include "QatGenericFunctions/Parameter.h"
#include <iostream>

FunctionTesterWindow::FunctionTesterWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::FunctionTesterWindow)
{
    ui->setupUi(this);
    QObject::connect(ui->adjustButton,&QRadioButton::clicked,this,&FunctionTesterWindow::setMode);
    QObject::connect(ui->xDial,&QDial::valueChanged,this,&FunctionTesterWindow::update);
    QObject::connect(ui->yDial,&QDial::valueChanged,this,&FunctionTesterWindow::update);
    QObject::connect(ui->actionQuit,&QAction::triggered,qApp,&QApplication::quit);


    PlotStream (ui->view->titleTextEdit())  << "Test CircuitFunction" << PlotStream::EndP();
    PlotStream (ui->view->xLabelTextEdit()) << "x" << PlotStream::EndP();
    PlotStream (ui->view->yLabelTextEdit()) << "y" << PlotStream::EndP();


    PlotFunction1D::Properties prop;
    prop.pen.setColor("red");
    pFPrime.setProperties(prop);
    prop.pen.setColor("blue");
    pFAntiDeriv.setProperties(prop);

    ui->view->setRect(PRectF{0.0,20.0,-2.0,2.0});

    ui->view->add(&pF);
    ui->view->add(&pFPrime);
    ui->view->add(&pFAntiDeriv);

    key.add(&pF,"f(x)");
    key.add(&pFPrime,"f'(x)");
    key.add(&pFAntiDeriv,"∫₀ˣ f(x')dx'");
    ui->view->add(&key);

}


FunctionTesterWindow::~FunctionTesterWindow()
{
    delete ui;
}
void FunctionTesterWindow::update() {
    f.pX()->setValue(ui->xDial->value() );
    f.pY()->setValue((ui->yDial->value()-50)/25.0 );
    ui->view->recreate();
}

void FunctionTesterWindow::setMode(bool mode) {
    std::cout << "HELLO from setMode with argument " << mode << std::endl;
    if (mode) {
        f.setAdjust();
    }
    else   {
      f.flash();
    }
    update();
}
