#ifndef FUNCTIONTESTERWINDOW_H
#define FUNCTIONTESTERWINDOW_H

#include <QMainWindow>
#include "CIRCUIT/CircuitFunction.h"
#include "QatPlotting/PlotFunction1D.h"
#include "QatPlotting/PlotKey.h"
#include "QatPlotting/RealArg.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class FunctionTesterWindow;
}
QT_END_NAMESPACE

class FunctionTesterWindow : public QMainWindow
{
    Q_OBJECT

public:
    FunctionTesterWindow(QWidget *parent = nullptr);
    ~FunctionTesterWindow();
    Genfun::CircuitFunction & getFunction() {return f;}

public slots:

    void update();
    void setMode(bool);


private:
    Ui::FunctionTesterWindow *ui;
    Genfun::CircuitFunction   f;


    PlotFunction1D pF{f};
    PlotFunction1D pFPrime{f.prime()};
    PlotFunction1D pFAntiDeriv{f.integrate(0.0),RealArg::Gt(0.0)};
    PlotKey        key{14.0,1.2};



};
#endif // FUNCTIONTESTERWINDOW_H
