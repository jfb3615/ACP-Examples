#include "CircuitStepper.h"
#include "QatGenericFunctions/Parameter.h"
#include "QatGenericFunctions/Variable.h"
#include "QatGenericFunctions/FixedConstant.h"
#include "QatGenericFunctions/Fcn.h"
#include "QatDataModeling/MinuitMinimizer.h"
// Constructor.  
CircuitStepper::CircuitStepper(const Circuit * circuit):
  m_circuit(circuit),
  m_incidenceMatrix(circuit->getIncidenceMatrix()),
  m_CMatrix(circuit->getCMatrix()),
  m_ZMatrix(Eigen::MatrixXd::Zero(m_incidenceMatrix.rows()+m_CMatrix.rows(),
				  m_incidenceMatrix.cols()+m_CMatrix.cols()))
{

  for (size_t e=0;e<M;e++) {
    const BipolarElement *be=circuit->getElement(e);
    // Obtain the function transformer current, derives from voltage.
    {
      const Genfun::CircuitFunction & fcn=m_V.back();
      std::shared_ptr<const Genfun::AbsFunction> f=be->currentFromVoltage(fcn,0.0);
      m_IFromV[e]=f;

    }

    // Obtain the voltage vs. time, e.g. from voltage sources
    {
      m_VFromT[e]=be->voltageFromTime();
    }
  }
  // Make the "Z-matrix"
  m_ZMatrix.topLeftCorner(m_incidenceMatrix.rows(), m_incidenceMatrix.cols())=m_incidenceMatrix;
  m_ZMatrix.bottomRightCorner(m_CMatrix.rows(), m_CMatrix.cols())=m_CMatrix;
  std::cout << "---Z-matrix-------" << std::endl;
  std::cout << m_ZMatrix << std::endl;
  std::cout << std::endl;
}


// Move by one step, preparing for function updates:
void CircuitStepper::step(double delta) {
  m_time+=delta;
  using namespace Genfun;
  if (!m_initialized) {  // Start the stepping:
    m_parameters.clear();
    m_parameters.reserve(2*M);
    for (size_t i=0;i<M;i++) {
      auto m=m_parameters.begin()+2*i,b=m+1;
      m_parameters.emplace(m, "M"+std::to_string(i),0.0, -1.0E6, 1.0E6);
      m_parameters.emplace(b, "B"+std::to_string(i),0.0, -1.0E6, 1.0E6);
    }

    
    MinuitMinimizer minimizer(false);
    for (Parameter & p : m_parameters) {
      minimizer.addParameter(&p);
    }
    minimizer.addStatistic(this);
    minimizer.minimize();

    for (Parameter & p : m_parameters) {
      p.setValue(minimizer.getValue(&p));
    }

    
    for (size_t i=0;i<M;i++) {
	int m=2*i,b=m+1;
	m_V[i].pushPoint(0,m_parameters[b].getValue(),m_parameters[m].getValue());
	m_V[i].pushPoint(delta,m_parameters[m].getValue()*delta+m_parameters[b].getValue(), m_parameters[m].getValue());
    }
    
    m_parameters.clear();
    m_initialized=true;
  }
  else {
    for (size_t i=0;i<M;i++) m_V[i].setAdjust(CircuitFunction::XYQADJUST);
    MinuitMinimizer minimizer(false);

    
    for (size_t i=0;i<M;i++) {
      m_V[i].pX()->setValue(delta);
      m_V[i].pY()->setName("Y"+std::to_string(i));
      minimizer.addParameter(m_V[i].pY());
    }
    minimizer.addStatistic(this);
    minimizer.minimize();

    
    for (size_t i=0;i<M;i++) {
      m_V[i].pY()->setValue(minimizer.getValue(m_V[i].pY()));
      m_V[i].flash();
    }

  }
}

void check(double x) {
  if (!std::isfinite(x)) throw std::runtime_error("Infinite value");
}

// Adjust the parameters to satisfy topological constraints:
double CircuitStepper::operator() () const {
  using namespace Genfun;
  if (!m_initialized) {
    double retVal{0.0};
    for (double time : {0.0, m_time}) {
      Eigen::VectorXd U=Eigen::VectorXd::Zero(M);
      Eigen::VectorXd I=Eigen::VectorXd::Zero(M);
      Variable T;
      FixedConstant ZERO(0.0);
      std::vector<Fcn>               IFunctions0(M);
      for (size_t i=0;i<M;i++) {
	if (m_IFromV[i] && m_VFromT[i]) {
	  std::ostringstream msg;
	  msg << "Error 1 in circuit configuration.  Offence commited by " << m_circuit->getElement(i)->getName();
	  throw std::runtime_error(msg.str());
	}
	else if (m_IFromV[i]) {
	  size_t m=2*i,b=m+1;
	  GENFUNCTION fV=m_parameters[m]*T+m_parameters[b];
	  U[i]= fV(time);
	  std::shared_ptr<const Genfun::AbsFunction> fI=m_circuit->getElement(i)->currentFromVoltage(fV,time);
	  I[i]=(*fI)(time);
	}
	else if (m_VFromT[i]) {
	  U[i]=(*m_VFromT[i])(time);
	  size_t m=2*i,b=m+1;
	  GENFUNCTION fI=m_parameters[m]*T+m_parameters[b];
	  I[i]=fI(time);
	}
	else {
	  std::ostringstream msg;
	  msg << "Error 2 in circuit configuration.  Offence commited by " << m_circuit->getElement(i)->getName();
	  throw std::runtime_error(msg.str());
	}
      }
      Eigen::VectorXd X=Eigen::VectorXd::Zero(2*M);
      X.head(M)=I;
      X.tail(M)=U;
      
      Eigen::VectorXd Y=m_ZMatrix*X;
      retVal += Y.squaredNorm();
    }
    return retVal;
  }
  else {
    Eigen::VectorXd U=Eigen::VectorXd::Zero(M);
    Eigen::VectorXd I=Eigen::VectorXd::Zero(M);
    for (size_t i=0;i<M;i++) {
      if (m_IFromV[i]) {
	GENFUNCTION fV=m_V[i];
	U[i]= fV(m_time);  check(U[i]);
	std::shared_ptr<const Genfun::AbsFunction> fI=m_circuit->getElement(i)->currentFromVoltage(m_V[i],0);
	I[i]=(*fI)(m_time); check(I[i]);
      }
      else if (m_VFromT[i]) {
	U[i]=(*m_VFromT[i])(m_time); check(I[i]);
	GENFUNCTION fI=m_V[i];   // m_V is hereby declared a misnomer.  We need to change the name because
	I[i]=fI(m_time);     check(I[i]);       // in this context it si representing a current:
      }
    }
    Eigen::VectorXd X=Eigen::VectorXd::Zero(2*M);
    X.head(M)=I;
    X.tail(M)=U;
    
    Eigen::VectorXd Y=m_ZMatrix*X;
    return 1000.0*Y.squaredNorm();
  }
}
