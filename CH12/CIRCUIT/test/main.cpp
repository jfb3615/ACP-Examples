#include "functiontesterwindow.h"

#include <QApplication>
#include <cmath>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    FunctionTesterWindow w;

    for (int i=0;i<100;i++) {
      w.getFunction().pushPoint(i/10.0,sin(i/10.0));//,cos(i/10.0)/10.0);
    }


    w.show();
    return a.exec();
}
