#pragma once
#include "CircuitIntegrator.h"
#include "QatGenericFunctions/Variable.h"
#include "QatGenericFunctions/Sigma.h"
#include "Circuit/Path.h"
#include "Eigen/Dense"
#include <deque>
#include <optional>

class Circuit;
class PathMonger;

class DefaultCircuitStepper: public CircuitStepper{
  
public:
  
  DefaultCircuitStepper(const Circuit & circuit);
  
  virtual ~DefaultCircuitStepper();
  virtual void step (CircuitIntegrator::CircuitData  * data, size_t iStep) const override final;

private:
  
  Eigen::VectorXd doStep(const Eigen::VectorXd & inputVariables0,
			 const Eigen::VectorXd & inputVariables1,
			 const Eigen::VectorXd & impressedDeltaV,
			 double time0,
			 double time ) const;
  
  const Circuit & circuit;
  const PathMonger monger;
  const size_t N;
  const size_t M;
  Eigen::MatrixXi A;
  
  const double deltaT{0.001};
  Genfun::Variable T;
  Genfun::GENFUNCTION F0{T*(T-deltaT)/(2.0*deltaT*deltaT)};
  Genfun::GENFUNCTION F1{-(T+deltaT)*(T-deltaT)/(deltaT*deltaT)};
  Genfun::GENFUNCTION F2{T*(T+deltaT)/(2.0*deltaT*deltaT)};
  mutable std::deque<Eigen::VectorXd> vHistory;    
  
  using DirectedElement=std::pair<const CircuitElement *,int>;
  std::vector<Genfun::Sigma>   GF; // 
  Eigen::Array<DirectedElement,Eigen::Dynamic,Eigen::Dynamic> VF; // N*M
};

