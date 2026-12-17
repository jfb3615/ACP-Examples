#include "Circuit/Circuit.h"
#include "CircuitIntegrator.h"
#include "QatGenericFunctions/AbsFunction.h"
#include "DefaultCircuitStepper.h"
#include <set>
#include <memory>
#include <vector>

  class CircuitIntegrator::CircuitFunction : public Genfun::AbsFunction {
    
    FUNCTION_OBJECT_DEF(CircuitFunction)
    
    public:
    
    // Constructor
    CircuitFunction(std::shared_ptr<CircuitIntegrator::CircuitData>  & data, size_t index);
    
    // Destructor
    virtual ~CircuitFunction();
    
    // Copy constructor
    CircuitFunction(const CircuitFunction &right);
    
    // Retreive function value
    virtual double operator ()(double argument) const;
    virtual double operator ()(const Genfun::Argument & a) const {return operator() (a[0]);}
    
  private:
    
    // It is illegal to assign a CircuitFunction
    const CircuitFunction & operator=(const CircuitFunction &right);
    
    // The shared data:
    std::shared_ptr<CircuitData>       _data{};
    const size_t                       _index;
    
  };
  

  FUNCTION_OBJECT_IMP(CircuitIntegrator::CircuitFunction)

  CircuitIntegrator::CircuitFunction::CircuitFunction(std::shared_ptr<CircuitData> & data, size_t index)
  :_data(data),
  _index(index)
  {
  }

  CircuitIntegrator::CircuitFunction::~CircuitFunction() 
  {
  }

  CircuitIntegrator::CircuitFunction::CircuitFunction(const CircuitFunction & right)
    :AbsFunction(right),
     _data(right._data),
     _index(right._index)
  {
  }


  double CircuitIntegrator::CircuitFunction::operator() (double t) const {

    if (t<0) return 0;
    size_t pos=_data->_stepper->pos(t);

    if (pos>=_data->_fx.size()) _data->_stepper->step(_data.get(),pos);
    
    return _data->_fx[pos].variable[_index];

  }
  
  CircuitIntegrator::CircuitIntegrator(const Circuit & circuit) {
    size_t N=countLoops(circuit);
    std::cout << "HELLO from circuit integrator......" << std::endl;
    std::cout << "Creating the data cache............" << std::endl;
    _data=std::make_unique<CircuitData>();
    std::cout << "Initializing the starting values..." << std::endl;
    _data->_startingValues=Eigen::VectorXd::Zero(2*N);
    std::cout << "Creating the stepper..............." << std::endl;
    _data->_stepper=std::make_unique<DefaultCircuitStepper>(circuit); 
    for (size_t i=0;i<2*N;i++) {
      _fcn.emplace_back(new CircuitFunction(_data,i));
    }
  }

  int  CircuitIntegrator::getNumIndependentCurrents() const {
    return _fcn.size();
  }

  const Genfun::AbsFunction *CircuitIntegrator::getIndependentCurrent(int i) const {
    return _fcn[i];
  }



