#include "CIRCUIT/CircuitViewer.h"
#include "CIRCUIT/Path.h"
#include <QToolBar>
#include <QAction>
#include <QGraphicsEllipseItem>
#include <QGraphicsItem>
#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QPainterPath>
#include <QPainter>
#include <QPen>
#include <QPolygonF>
#include <QPointF>
#include <QRectF>
#include <QBrush>
#include <QLineF>
#include <QApplication>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <numbers>

constexpr qreal symbolHalfLength = 25.0;
constexpr qreal pinRadius = 4.0;

class CircuitSymbolItem final : public QGraphicsItem {
public:
  
  CircuitSymbolItem(const Component* component, QString name)
    : component_(component), name_(std::move(name)) {}
  
  QRectF boundingRect() const override {
    return {-symbolHalfLength - 8.0, -34.0,
	    (symbolHalfLength + 8.0) * 2.0, 52.0};
  }
  
  void setPen(const QPen & pen) {
    pen_=pen;
  }
  
  const Component * getComponent() const {
    return component_;
  }
  
  // Decode the symbol encodings and draw the circuit component:
  
  void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override {
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(Qt::black, 2.0));
    painter->setPen(pen_);
    painter->setBrush(Qt::white);
    
    const std::vector<std::pair<double,double>> & symbol=component_->symbol();
    const std::vector<std::pair<Component::SymbolSegmentType, size_t>> & symbolTypeAndNumber= component_->symbolTypeAndNumber();
    size_t cc{0};
    for (const auto & [type, num] : symbolTypeAndNumber) {
      if (type==Component::POLYLINE) {
	QPolygonF zz;
	for (int i=0; i<num; i++) {
	  zz << QPointF(symbol[cc+i].first,symbol[cc+i].second);
	}
	cc+=num;
	painter->drawPolyline(zz);
      }
      else if (type==Component::ELLIPSE) {
	painter->drawEllipse(QPointF(symbol[cc+0].first,symbol[cc+0].second),symbol[cc+1].first,symbol[cc+1].second);
	cc+=2;
      }
      else if (type==Component::CUBIC) {
	QPainterPath path;
	for (int i=0;i<num;i++) {
	  
	  path.moveTo(symbol[cc+0].first,symbol[cc+0].second);
	  
	  double x1=symbol[cc+1].first;
	  double x2=symbol[cc+1].second;
	  double x3=symbol[cc+2].first;
	  double x4=symbol[cc+2].second;
	  double x5=symbol[cc+3].first;
	  double x6=symbol[cc+3].second;
	  path.cubicTo(x1,x2,x3,x4,x5,x6);
	  cc+=3;
	}
	painter->drawPath(path);	  }
      else {
	throw std::runtime_error("Unknown circuit symbol type");
      }
    }
    
    painter->setPen(Qt::black);
    painter->drawText(QRectF(-35.0, -34.0, 70.0, 16.0),
		      Qt::AlignCenter, name_);
    QPen pen;
    pen.setColor("blue");
    pen.setWidth(3);
    painter->setPen(pen);

    QFont font;
    font.setPointSize(16);
    painter->setFont(font);
    
    painter->drawText(
		      QRectF{-symbolHalfLength - 10.0, 0, 30 , 30},
		      Qt::AlignCenter, "→");
   
  }
  
private:
  const Component *component_;
  QString name_;
  QPen    pen_{Qt::black, 2};
};



QPointF toScenePoint(std::pair<double,double>  point) {
  return {point.first, point.second};
}



void populateScene(const Circuit& circuit, QGraphicsScene& scene,
		   std::vector<CircuitSymbolItem *> & symbolVector) {
  
  scene.clear();
  
  for (size_t e=0;e<circuit.getNumComponents();e++) {
    const Component *component=circuit.getComponent(e);
    QString label = QString::fromStdString(component->getName());

    QPointF first  = toScenePoint(component->getPin(0)->getPoint());;
    QPointF second = toScenePoint(component->getPin(1)->getPoint());;

    const QPointF delta = second- first;
    const qreal distance = std::hypot(delta.x(), delta.y());

    
    const QPointF direction = delta / distance;
    const QPointF center = (first + second) / 2.0;
    const QPointF offset = direction * symbolHalfLength;
    
    auto* firstWire = scene.addLine(QLineF(first, center - offset),
				    QPen(Qt::black, 1.5));
    firstWire->setZValue(-1.0);
    auto* secondWire = scene.addLine(QLineF(center + offset, second),
				     QPen(Qt::black, 1.5));
    secondWire->setZValue(-1.0);
    
    auto* symbol = new CircuitSymbolItem(component, label);
    symbol->setData(0, label);
    symbol->setPos(center);
    symbol->setRotation(std::atan2(delta.y(), delta.x()) * 180.0 / std::numbers::pi);
    symbol->setZValue(1.0);
    scene.addItem(symbol);
    symbolVector.push_back(symbol);
    
  }
  
  
  // Put black dots for circuit pins:
  for (size_t p=0;p<circuit.getNumPins();p++) {
    const Pin *pin=circuit.getPin(p);
    const QPointF position = toScenePoint(pin->getPoint());
    auto* dot = scene.addEllipse( QRectF(position.x() - pinRadius, position.y() - pinRadius,
					 pinRadius * 2.0, pinRadius * 2.0),
				  QPen(Qt::black, 1.0), QBrush(Qt::black));
    dot->setZValue(2.0);
  }
  
  scene.setSceneRect(scene.itemsBoundingRect().adjusted(-30.0, -30.0, 30.0, 30.0));
}



// This class catches the "Next" action. The next action moves the viewer through the
// list of independent closed paths found by the PathMonger, these are all supposed
// to be independent but visual inspection will say for sure. 
class SignalCatcher:public QObject {
  
  Q_OBJECT
  
public:
  
  // Constructor:
  SignalCatcher(const PathMonger & monger, const std::vector<CircuitSymbolItem *>  & symbolVector) :
    symbolVector(symbolVector), monger(monger){;}

public slots:
  
  // Update to the next path or if we are finished return to black. 
  void update() {
    pathNumber++;
    pathNumber %= (monger.getNumPaths()+1);
    for (CircuitSymbolItem  *item : symbolVector) {
      if (pathNumber==monger.getNumPaths()) {
	item->setPen(QPen(Qt::black, 2));
	pathNumber==-1;
      }
      else {
	Path p=monger.getPath(pathNumber);
	if (p.contains(item->getComponent())) {
	  item->setPen(QPen(Qt::red,4));
	}
	else {
	  item->setPen(QPen(Qt::black, 2));
	}
      }
      item->update();
    }
  }
  //
private:
  
  int                                      pathNumber{-1};                    
  const PathMonger                       & monger;
  const std::vector<CircuitSymbolItem *> & symbolVector;
  
};
  



// This class inherits from QGraphicsView. It creates the scene, adds it to the view
// and sets up user interactions.  
CircuitView::CircuitView(const Circuit& circuit)
  : QGraphicsView() {
  
  // Arrange for the program to exit when the user hits the "q" key:   
  QAction  *quitAction=addAction("Quit");
  quitAction->setShortcut(QKeySequence("q"));
  QObject::connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);
  
  static std::vector<CircuitSymbolItem *> symbolVector;





  static PathMonger monger(circuit);
  static SignalCatcher signalCatcher(monger,symbolVector);

  // Arrange for the next independent loop be drawn when the user hits the "n" key:
  QAction  *nextAction=addAction("Next");
  nextAction->setShortcut(QKeySequence("n"));
  QObject::connect(nextAction, &QAction::triggered, &signalCatcher, &SignalCatcher::update);


  

  
  // Create the scene
  auto* circuitScene = new QGraphicsScene(this);

  // Add the scene to the viewer:
  setScene(circuitScene);
  
  //Put the circuit components in the scene:
  populateScene(circuit, *circuitScene, symbolVector);
  
  setWindowTitle(QStringLiteral("Circuit Viewer"));
  resize(800, 600);
}


#include "CircuitViewer.moc"

