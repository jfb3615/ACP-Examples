#include "Circuit/Integral.h"
namespace Genfun {

  FUNCTION_OBJECT_IMP(Integral)

  // Constructor:
  Integral::Integral(GENFUNCTION original, double startFrom):
  AbsFunction(),
    m_original{original.clone()},
    F{(*m_original.get())(T)},
    m_start{startFrom}
  {
    integrator.addDiffEquation(&F,"ToIntegrate", m_start);
    integrator.addDiffEquation(&G,"TimeTicker",  0.0);
  }
  
  // Destructor:
  Integral::~Integral (){
  }

  // Copy Constructor:
  Integral::Integral(const Integral & right):
    AbsFunction(),
    m_original{right.m_original->clone()},
    F{(*m_original.get())(T)},
    m_start{right.m_start}
   
  {
    integrator.addDiffEquation(&F,"ToIntegrate", m_start);
    integrator.addDiffEquation(&G,"TimeTicker",  0.0);
  }
  
  // Function Call
  double Integral::operator() ( double x) const {
    return (*integrator.getFunction(0))(x);
  }

  
  // Partial Derivative
  Derivative Integral::partial(unsigned int index) const {
    std::shared_ptr<const AbsFunction> deriv(m_original->clone());
    return Derivative(deriv);
  }
}
