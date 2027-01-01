#include "QatGenericFunctions/AbsFunction.h"
#include <memory>
//------------------------------------------------------------------------------------------------------------//
//                                                                                                            //
//  This function of one variable can be used with steppers, because it can be built up step by step.         //
//  There are three ways of doing this:                                                                       //
//         1) Use the pushPoint(x,y) to add points x,y .                                                      //
//         2) Use the pushPoint(x,y,y') to add points. y' is the slope of the curve at the  endpoint.         //
//         3) Set the function in "adjust" mode, adjust parameters pX, pY, then "flash" to accept.            //
//                                                                                                            //
//------------------------------------------------------------------------------------------------------------//
#ifndef _CircuitFunction_h_
#define _CircuitFunction_h_
namespace Genfun {
  class CircuitFunctionIntegral;
  class CircuitFunction:public AbsFunction {
    
    FUNCTION_OBJECT_DEF(CircuitFunction)
    
    public:

    // Constructor:
    CircuitFunction();

    // Destructor:
    virtual ~CircuitFunction()=default;
    
    // Copy, Move Constructor:
    CircuitFunction (const CircuitFunction & right)=default;
    CircuitFunction (CircuitFunction &&      right)=default;
    
    // Retrieve function value (here for function of one variable)
    virtual double operator ()(double argument) const;
    virtual double operator ()(const Argument & a) const {return operator() (a[0]);}
    
    // Derivative.  (here we provide)
    Derivative partial (unsigned int) const;
    
    // Does this function have an analytic derivative?  (here we say yes)
    virtual bool hasAnalyticDerivative() const {return true;}

        // Does this function have an analytic derivative?  (here we say yes)
    virtual bool hasAnalyticAntiderivative(double x) const {return true;}

    virtual Antiderivative integrate(double x0=0) const override final;
    
    // Add a point.
    void pushPoint(double x, double y) const;
    void pushPoint(double x, double y, double q) const;

    // Pop point:
    void popPoint();

    // adjust endpoint.  Position of endpoint controlled by parameters. 
    void setAdjust ();

    // flash endpoint.  Push adjusted values to the end-of-buffer if in
    // adjust mode.  Otherwise, the call has no effect.
    void flash();

    // Get minimum and maximum values of the function. 
    double min() const;
    double max() const;

    // Parameters which control the location of the endpoint 
    Genfun::Parameter *pX(); 
    Genfun::Parameter *pY(); 

  private:
    class Clockwork;
    std::shared_ptr<Clockwork> c;



    // No Assignment operator
    CircuitFunction & operator=(const CircuitFunction &right)=delete;

    // Constructor:
    CircuitFunction(std::shared_ptr<Clockwork> cPtr);


    
    friend class CircuitFunctionIntegral;
    friend class CircuitFunctionDerivative;



  };



  class CircuitFunctionDerivative:public AbsFunction {
    
    FUNCTION_OBJECT_DEF(CircuitFunctionDerivative)
    
    public:
    
    // Constructor:
    CircuitFunctionDerivative(std::shared_ptr<CircuitFunction::Clockwork> cPtr);
    
    // Destructor:
    virtual ~CircuitFunctionDerivative()=default;
    
    // Copy Constructor:
    CircuitFunctionDerivative (const CircuitFunctionDerivative & right)=default;
    
    // Retrieve function value (here for function of one variable)
    virtual double operator ()(double argument) const;
    virtual double operator ()(const Argument & a) const {return operator() (a[0]);}
    
  private:
    
    std::shared_ptr<CircuitFunction::Clockwork> c;
    
    // No Assignment operator
    CircuitFunctionDerivative & operator=(const CircuitFunctionDerivative &right)=delete;
    
    
  };

  
  
  class CircuitFunctionIntegral:public AbsFunction {
    
    FUNCTION_OBJECT_DEF(CircuitFunctionIntegral)
    
    public:
    
    // Constructor:
    CircuitFunctionIntegral(std::shared_ptr<CircuitFunction::Clockwork> cPtr);
    
    // Destructor:
    virtual ~CircuitFunctionIntegral()=default;
    
    // Copy Constructor:
    CircuitFunctionIntegral (const CircuitFunctionIntegral & right)=default;
    
    // Retrieve function value (here for function of one variable)
    virtual double operator ()(double argument) const;
    virtual double operator ()(const Argument & a) const {return operator() (a[0]);}
    
    // Derivative.  (here we provide)
    Derivative partial (unsigned int) const;
    
    // Does this function have an analytic derivative?  (here we say yes)
    virtual bool hasAnalyticDerivative() const {return true;}
    
  private:
    
    std::shared_ptr<CircuitFunction::Clockwork> c;
    
    // No Assignment operator
    CircuitFunctionIntegral & operator=(const CircuitFunctionIntegral &right)=delete;
    
    
  };
  
}
#endif
