#include "DefaultCircuitStepper.h"
#include "CircuitIntegrator.h"
#include "Eigen/Dense"
#include "QatGenericFunctions/InterpolatingPolynomial.h"
#include "QatGenericFunctions/Sigma.h"
#include <deque>
#include "omp.h"

DefaultCircuitStepper::DefaultCircuitStepper(const Circuit & circuit):
  circuit(circuit),monger(circuit),
  N{monger.getNumPaths()},
  M{circuit.elements().size()},
  A{Eigen::MatrixXi::Zero(N,M)} {
  
  
  //    const size_t N{monger.getNumPaths()};
  // const size_t M{circuit.elements().size()};					 
  // Associate an independent current with each branch. 
  
  // For each path i, for each element j=:
  // Fill with "1" if element is traversed forward.
  // Fill with "-1" if element is traversed in reverse;
  // Fill with "0"  if element is not traversed in path:
  
  
  for (int k=0;k<M;k++) {
    const auto & e=circuit.elements()[k];
    for (int j=0;j<N;j++ ) {
      const auto & p=monger.getPath(j);
      if (p.contains(e.get())) {
	const Path::Terminal *t=p.get(e.get());
	if (t) {
	  if (t->terminal==1) {
	    A(j,k)=1;
	  }
	  else {
	    A(j,k)=-1;
	  }
	}
      }
    }
  }
  GF.resize(2*N);
  
  
  {
    for (size_t i=0;i<N;i++) {
      size_t c{0};
      const Path & p=monger.getPath(i);
      for (size_t k=0;k<M;k++) {
	const auto & e=circuit.elements()[k];    // k. the element
	if (p.contains(e.get())) { 
	  const Genfun::AbsFunction *vVsT=e->voltageVsTime();
	  if (vVsT) {
	    int sign=A(i,k);
	    GF[c].accumulate((*vVsT)*sign);
	    GF[c+1].accumulate(vVsT->prime()*sign);
	  }
	}
      }
      c+=2;
    }
  }
  VF=Eigen::Array<DirectedElement,Eigen::Dynamic,Eigen::Dynamic>(N,M);
  {
    for (size_t i=0;i<N;i++) {
      const Path & p=monger.getPath(i);
      for (size_t k=0;k<M;k++) {
	const auto & e=circuit.elements()[k];
	int sign=A(i,k);
	if (p.contains(e.get())) {
	  VF(i,k)=std::make_pair(e.get(),sign);
	}
	else {
	  VF(i,k)=std::make_pair(nullptr,sign);
	}
      }
    }
  }
}


DefaultCircuitStepper::~DefaultCircuitStepper() {
}

void DefaultCircuitStepper::step (CircuitIntegrator::CircuitData *data, size_t pos) const {
  
  const double time= pos*stepsize;


  // Compute the vector of impressed voltages (first derivatives, second derivatives)
  Eigen::VectorXd G=Eigen::VectorXd::Zero(2*N);
  Eigen::VectorXd X0={data->_fx. back().variable},X00{X0};
  const double & h=stepsize;
  const double time0=time-h;
  {
    size_t c{0};
    for (int i=0;i<N;i++) {
      X0[c+1]+=1.0*h;
      X0[c]=X0[c]*h;
      c+=2;
    }
  }
  for (int attempts=0;attempts<4;attempts++) {
  
#pragma omp parallel for
    for (int i=0;i<2*N;i++) {
      G(i)=GF[i](time) - GF[i](time-h);
    }
    
    
    Eigen::VectorXd F0=doStep(X00,X0, G, time0, time);
    Eigen::MatrixXd Jacobian=Eigen::MatrixXd::Zero(2*N,2*N);

#pragma omp parallel for
    for (int i=0;i<X0.size();i++) {
      {
	Eigen::VectorXd XPlus{X00},XMinus{X00};
	XPlus(i) +=1.0E-8;	
	XMinus(i)-=1.0E-8;
	Eigen::Vector XUp=doStep(X00, XPlus,  G, time0, time);
	Eigen::Vector XDn=doStep(X00, XMinus, G,  time0, time);
	Jacobian.col(i)= (XUp-XDn)/2.0E-8;
      }
    }
    Eigen::VectorXd DeltaX=Jacobian.inverse()*F0;
 
    X0-=DeltaX;
    if (!std::isfinite(X0(0))) std::cout << "!" << std::endl;

    if (DeltaX.norm()<1.0E-10) {
      break;
    }
  }
  data->_fx.emplace_back(X0,time);
}

Eigen::VectorXd DefaultCircuitStepper::doStep(const Eigen::VectorXd & X00, // current at point t0
					      const Eigen::VectorXd & X0,  // current at point t1=t0+h
					      const Eigen::VectorXd & G,   // Delta impressed voltage
					      double time0,
					      double time) const {
  using namespace Genfun;

  double dt{time-time0};
  Variable T;
  GENFUNCTION Z=   (T-time0)/(time-time0);
  GENFUNCTION ZBar=(T-time)/(time0-time);
  GENFUNCTION ZZDT=Z*ZBar*dt;
  
  // For each element, construct the sum of current 
  std::vector<Genfun::Sigma> sumCurrents(M);
#pragma omp parallel for
  for (int k=0;k<M;k++) {
    for (int j=0;j<N;j++) {
      int sign = A(j,k);
      //      GENFUNCTION IFromElement=sign*(X00[j]+(X0[j]-X00[j])*(T-time0)/(time-time0));
      double dx{X0[j]-X00[j]};
      double m{dx/dt};
      GENFUNCTION IFromElement=sign*(ZBar*X00[2*j] +Z*X0[2*j] + ZZDT*((m-X0[2*j+1])*Z + (X00[2*j+1]-m)*ZBar));
      sumCurrents[k].accumulate(IFromElement);
    }
  }
  
  Eigen::VectorXd F=Eigen::VectorXd::Zero(2*N);
  size_t c{0};
  //#pragma omp parallel for  ... not here though. 
  for (int i=0;i<N;i++) {
    double VSum{0}, VSumPrime{0};
    for (int k=0;k<M;k++) {
      if (A(i,k)!=0) {
	auto [element, sign] =VF(i,k);
	if (element) {
	  auto vFromI=element->voltageFromCurrent(sumCurrents[k],time0);
	  
	  if (vFromI) {
	    VSum           +=sign*((*vFromI)(time)-(*vFromI)(time0));
	    VSumPrime      +=sign*(vFromI->prime()(time)-vFromI->prime()(time0));
	  }
	}
      }
    }

    F(c)=VSum;
    F(c+1)=VSumPrime;
    c+=2;
  }
  return F+G;
}

