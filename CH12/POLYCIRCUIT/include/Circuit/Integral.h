#include "QatGenericFunctions/AbsFunction.h"
#include "QatGenericFunctions/RKIntegrator.h"
#include "QatGenericFunctions/ButcherTableau.h"
#include "QatGenericFunctions/SimpleRKStepper.h"
#include "QatGenericFunctions/FixedConstant.h"
//------------------------------------------------------------------------------------------------------------//
//                                                                                                            //
//                                                                                                            //
//                                                                                                            //
//------------------------------------------------------------------------------------------------------------//
#ifndef _Integral_h_
#define _Integral_h_
namespace Genfun {
  class Integral:public AbsFunction {
    
    FUNCTION_OBJECT_DEF(Integral)
    
    public:
    
    // Constructor:
    Integral(GENFUNCTION original, double startFrom=0);
    
    // Destructor:
    virtual ~Integral();
    
    // Copy Constructor:
    Integral (const Integral & right);
    
    // Retrieve function value (here for function of one variable)
    virtual double operator ()(double argument) const;
    virtual double operator ()(const Argument & a) const {return operator() (a[0]);}
    
    // Derivative.  (here we provide)
    Derivative partial (unsigned int) const;

    // Does this function have an analytic derivative?  (here we say yes)
    virtual bool hasAnalyticDerivative() const {return true;}

  private:
    
    const Integral & operator=(const Integral &right)=delete;

    std::unique_ptr<Genfun::AbsFunction> m_original{};
    Variable       T{1,2};
    FixedConstant  I{1.0};
    GENFUNCTION    F;
    GENFUNCTION    G{I%I};
    double    m_start{0};
    //    Genfun::EulerTableau    euler;
    //Genfun::SimpleRKStepper stepper{euler,0.0001};
    Genfun::RKIntegrator    integrator;//{&stepper};
  };
}
#endif
