#include "CircuitFunction.h"
#include "QatGenericFunctions/Parameter.h"
#include <cmath>
#include <algorithm>
namespace Genfun {

  class CircuitFunction::Clockwork {
  public:
    std::vector<std::pair<double,double>> xPoints;
    std::vector<double>                   Q;
    std::vector<double>                   cumul;
    Parameter                     pX{"X", 0.0, -1.0E6, 1.0E6}; // X  coordinate, final step
    Parameter                     pY{"Y", 0.0, -1.0E6, 1.0E6}; // Y  coordinate, final step
    Parameter                     pQ{"Q", 0.0, -1.0E6, 1.0E6}; // Y' coordinate, final step
    AdjustMode                            mode{NOADJUST};


      // Add a point.
    void pushPoint(double x, double y) ;
    void pushPoint(double x, double y, double q) ;

    // Pop point:
    void popPoint();

  };
  
  FUNCTION_OBJECT_IMP(CircuitFunction)

  CircuitFunction::CircuitFunction(std::shared_ptr<CircuitFunction::Clockwork> cPtr):AbsFunction(),c{cPtr}
  {
  }
  
  // Constructor:
  CircuitFunction::CircuitFunction():AbsFunction(),c{std::make_unique<Clockwork>()}
  {
  }
    
  // Function Call
  double CircuitFunction::operator() ( double x) const {

   
    if (c->xPoints.size()==0) return 0;
    if (c->mode!=NOADJUST) {
      pushPoint(c->xPoints.back().first+c->pX.getValue(),c->pY.getValue());
    }

    
    if (c->xPoints.size()==1) {
      if (c->mode!=NOADJUST) c->popPoint();
      return c->xPoints[0].second;
    }
    
    std::pair<double,double> fk(x,0.0);
    auto  n=std::lower_bound(c->xPoints.begin(),c->xPoints.end(), fk, [] (const std::pair<double,double> & y,
									  const std::pair<double,double> &z) {return y.first<z.first;});

    unsigned int i = n-c->xPoints.begin();
    if (i==0) {      
      double x0=c->xPoints[0].first;
      double y0=c->xPoints[0].second;
      double m = c->Q[0];
      if (c->mode!=NOADJUST) c->popPoint();
      return y0 + m*(x-x0);
      }
    else if (i==c->xPoints.size()) {
      unsigned int N=c->xPoints.size()-1;
      double x0=c->xPoints[N].first;
      double y0=c->xPoints[N].second;
      double m = c->Q[N];
      if (c->mode!=NOADJUST) c->popPoint();
      return y0 + m*(x-x0);
    }
    else {

      double x0=c->xPoints[i-1].first;
      double x1=c->xPoints[i].first;
      double y0=c->xPoints[i-1].second;
      double y1=c->xPoints[i].second;
      double dx = x1-x0;
      double dy = y1-y0;
      double m = dy/dx;
      double Q0 = c->Q[i-1];
      double Q1 = c->Q[i];
      double a  = (Q0-m)*dx;
      double b  = (m-Q1)*dx;
      double t = (x-x0)/dx;
      double u = (1-t);
      if (c->mode!=NOADJUST) c->popPoint();
      return u*y0+t*y1 + t*u*(u*a + t*b);
    }
  }

  
  // Partial Derivative
  Derivative CircuitFunction::partial(unsigned int index) const {
    const AbsFunction & fPrime=CircuitFunctionDerivative(c);
    std::shared_ptr<const AbsFunction> deriv(fPrime.clone());
    return Derivative(deriv);
  }

  void CircuitFunction::pushPoint(double x, double y) const {
    c->pushPoint(x,y);
  }

  void CircuitFunction::pushPoint(double x, double y, double q) const {
    c->pushPoint(x,y,q);
  }

  // Add a point.
  void CircuitFunction::Clockwork::pushPoint(double x, double y)  {
    xPoints.emplace_back(x,y);
    size_t pSize=xPoints.size();
    if (pSize>1) {
      double q=(xPoints[pSize-1].second-xPoints[pSize-2].second) /
	(xPoints[pSize-1].first-xPoints[pSize-2].first);
      Q.emplace_back(q);
      if (pSize==2) Q.emplace_back(q);
    }


    size_t xSize=xPoints.size();
    if (xSize==1) {
      cumul.push_back(0.0);
    }
    else {
      double x0=xPoints[xSize-2].first;
      double x1=xPoints[xSize-1].first;
      double y0=xPoints[xSize-2].second;
      double y1=xPoints[xSize-1].second;
      double dx = x1-x0;
      double Q0 = Q[xSize-2];
      double Q1 = Q[xSize-1];
      double inc = ((y0+y1)/2.0 + dx/12.0*(Q0-Q1))*dx;
      cumul.push_back(inc+cumul.back());
    }
  }

  void CircuitFunction::Clockwork::pushPoint(double x, double y, double q) {
    xPoints.emplace_back(x,y);
    Q.emplace_back(q);
    size_t xSize=xPoints.size();
    
    if (xSize==1) {
      cumul.push_back(0.0);
    }
    else {
      double x0=xPoints[xSize-2].first;
      double x1=xPoints[xSize-1].first;
      double y0=xPoints[xSize-2].second;
      double y1=xPoints[xSize-1].second;
      double dx = x1-x0;
      double Q0 = Q[xSize-2];
      double Q1 = Q[xSize-1];
      double inc = ((y0+y1)/2.0 + dx/12.0*(Q0-Q1))/dx;
      cumul.push_back(inc+cumul.back());
    }
  }
  
  // Pop point:
  void CircuitFunction::Clockwork::popPoint() {
    xPoints.pop_back();
    Q.pop_back();
    cumul.pop_back();
    
  }
  void CircuitFunction::popPoint() {c->popPoint();}
  
  

  Antiderivative CircuitFunction::integrate(double) const {
    const CircuitFunctionIntegral gI=Genfun::CircuitFunctionIntegral(c);
    CircuitFunctionIntegral *ig=gI.clone();
    std::shared_ptr<const CircuitFunctionIntegral> antideriv(ig);
    return Antiderivative(antideriv);
  }


  Genfun::Parameter * CircuitFunction::pX() { return &c->pX;}
  Genfun::Parameter * CircuitFunction::pY() { return &c->pY;}
  Genfun::Parameter * CircuitFunction::pQ() { return &c->pQ;}

  double CircuitFunction::min () const {
    auto itr=std::min_element( c->xPoints.begin(), c->xPoints.end(),
			       [] (const std::pair<double,double> & xy0, const std::pair<double,double>  & xy1) { return xy0.second < xy1.second;});
    if (itr==c->xPoints.end()) throw std::range_error("Max elment not found");
    return itr->second;
    
  }

  double CircuitFunction::max () const {
    auto itr=std::max_element( c->xPoints.begin(), c->xPoints.end(),
			       [] (const std::pair<double,double> & xy0, const std::pair<double,double>  & xy1) { return xy0.second < xy1.second;});
    if (itr==c->xPoints.end()) throw std::range_error("Max elment not found");
    return itr->second;
  }
  
  FUNCTION_OBJECT_IMP(CircuitFunctionDerivative)

  // Constructor:
  CircuitFunctionDerivative::CircuitFunctionDerivative(std::shared_ptr<CircuitFunction::Clockwork> cPtr):AbsFunction(),c{cPtr}
  {
  }
    
  // Function Call
  double CircuitFunctionDerivative::operator() ( double x) const {
    if (c->xPoints.size()==0) return 0;
    if (c->mode!=CircuitFunction::NOADJUST) {
      c->pushPoint(c->xPoints.back().first+c->pX.getValue(),c->pY.getValue());
    }
    
    if (c->xPoints.size()==1) {
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return c->xPoints[0].second;
    }
    
    std::pair<double,double> fk(x,0.0);

    auto  n=std::lower_bound(c->xPoints.begin(),c->xPoints.end(), fk, [] (const std::pair<double,double> & y,
									  const std::pair<double,double> &z) {return y.first<z.first;});

    unsigned int i = n-c->xPoints.begin();
    if (i==0) {      
      double m = c->Q[0];
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return m;
    }
    else if (i==c->xPoints.size()) {
      unsigned int N=c->xPoints.size()-1;
      double m = c->Q[N];
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return m;
    }
    else {
      double x0=c->xPoints[i-1].first;
      double x1=c->xPoints[i].first;
      double dx = x1-x0;
      double Q0 = c->Q[i-1];
      double Q1 = c->Q[i];
      double t = (x-x0)/dx;
      double u = (1-t);
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return u*Q0+t*Q1;
    }
  }

  FUNCTION_OBJECT_IMP(CircuitFunctionIntegral)
  
  // Constructor:
  CircuitFunctionIntegral::CircuitFunctionIntegral(std::shared_ptr<CircuitFunction::Clockwork> cPtr):AbsFunction(),c{cPtr}
  {
  }
  
  // Function Call
  double CircuitFunctionIntegral::operator() ( double x) const {

    if (c->xPoints.size()==0) return 0;
    if (c->mode!=CircuitFunction::NOADJUST) {
      c->pushPoint(c->xPoints.back().first+c->pX.getValue(),c->pY.getValue());
    }

    
    if (c->xPoints.size()==1) {
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return c->xPoints[0].second;
    }

    std::pair<double,double> fk(x,0.0);

    auto  n=std::lower_bound(c->xPoints.begin(),c->xPoints.end(), fk, [] (const std::pair<double,double> & y,
									  const std::pair<double,double> &z) {return y.first<z.first;});

    unsigned int i = n-c->xPoints.begin();
    if (i==0) {      
      double m = c->cumul[0];
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return m;
    }
    else if (i==c->xPoints.size()) {
      unsigned int N=c->xPoints.size()-1;
      double m = c->cumul[N];
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      return m;
    }
    else {
      double x0=c->xPoints[i-1].first;
      double x1=c->xPoints[i].first;
      double dx = x1-x0;
      double C0 = c->cumul[i-1];
      double C1 = c->cumul[i];
      double t = (x-x0)/dx;
      double u = (1-t);
      if (c->mode!=CircuitFunction::NOADJUST) c->popPoint();
      double m= u*C0+t*C1;
      return m;
    }
  }


  
  // Partial Derivative
  Derivative CircuitFunctionIntegral::partial(unsigned int index) const {
    const AbsFunction & fPrime=CircuitFunction(c);
    std::shared_ptr<const AbsFunction> deriv(fPrime.clone());
    return Derivative(deriv);
  }

  void CircuitFunction::setAdjust (AdjustMode mode ){
    c->mode=mode;
  }

    // flash
  void CircuitFunction::flash() {
    pushPoint(c->xPoints.back().first+c->pX.getValue(),c->pY.getValue());
    c->mode=NOADJUST;
  }

     
  void CircuitFunction::dump() const {
    for (const auto [x,y] : c->xPoints) {
      std::cout << x  << " " << y << " "<< std::endl;
    }
  }

  
}
