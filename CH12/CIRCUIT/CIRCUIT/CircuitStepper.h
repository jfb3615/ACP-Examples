#pragma once
#include "CIRCUIT/Circuit.h"
#include "CIRCUIT/CircuitFunction.h"
#include "CIRCUIT/BipolarElement.h"
#include "Eigen/Dense"
#include "QatDataModeling/ObjectiveFunction.h"
#include "QatGenericFunctions/Parameter.h"
#include <vector>
class CircuitStepper: public ObjectiveFunction {

 public:

  // Constructor.  
  CircuitStepper(const Circuit * circuit);

  // Move by one step, preparing for function updates:
  void step(double delta);  

  // Adjust the parameters to satisfy topological constraints:
  virtual double operator() () const override final;

  size_t getNumVoltages() const {return m_V.size();}
  Genfun::CircuitFunction getVoltage(size_t i) { return m_V[i];}
  
 private:
  
  const Circuit                                              *m_circuit;
  const size_t                                                M{m_circuit->getNumElements()};
  const Eigen::MatrixXd                                       m_incidenceMatrix;
  const Eigen::MatrixXd                                       m_CMatrix;
  Eigen::MatrixXd                                             m_ZMatrix;
  std::vector<Genfun::CircuitFunction>                        m_V{M};
  std::vector<std::shared_ptr<const Genfun::AbsFunction >>    m_IFromV{M};
  std::vector<std::shared_ptr<const Genfun::AbsFunction >>    m_VFromT{M};
  double                                                      m_time{0.0};
  bool                                                        m_initialized{false};
  std::vector<Genfun::Parameter>                              m_parameters;
  
};
