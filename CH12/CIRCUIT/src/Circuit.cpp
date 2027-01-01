#include "CIRCUIT/Circuit.h"
#include "CIRCUIT/Path.h"
#include <iostream>
// Create nodes

bool directConnect(Pin *p, Pin *q) {
  for (size_t i=0;i<p->getNumWireConnections();i++) {
    for (size_t j=0;j<q->getNumWireConnections();j++) {
      if (p->getWireConnection(i).getComponent()==q->getWireConnection(j).getComponent()) {
	return true;
      }
    }
  }
  return false;
}

std::vector<Pin *> cluster (std::vector<Pin *> & vOpen) {

  std::vector<Pin *>  vClosed;
  
  // This routine should not be called with zero-sized vOpen
  if (vOpen.empty()) throw std::runtime_error("Whoops, look at cluster");

  // Seed the cluster.  One element --> open to closed.
  if (vClosed.empty()) {
    vClosed.push_back(vOpen[0]);
    vOpen.erase(vOpen.begin());
  }
  
  for (int j=0;j<vClosed.size();j++) {
    Pin * p=vClosed[j];
    for (int i=0;i<vOpen.size();i++) {
      Pin *q=vOpen[i];
      if (p!=q) {
	if (directConnect(p,q)) {
	  vClosed.push_back(q);
	  vOpen.erase(vOpen.begin()+i);
	}
      }
    }
  }
  return vClosed; 
}

void Circuit::createNodes() {
  std::vector<Pin *> unclustered{m_pin};
  while (!unclustered.empty()) {
    std::vector<Pin *> nextCluster=cluster(unclustered);
    m_node.emplace_back(std::make_unique<Node>());
    for (Pin * p : nextCluster) {
      p->setNode(m_node.back().get());
      if (p->isGrounded()) m_node.back()->setGrounded();
    }
  }
  size_t nGrounded=std::count_if(m_node.begin(),m_node.end(), [] (auto & n) { return n->isGrounded();});
  std::cout << nGrounded << " grounded nodes" << std::endl;

  
  size_t erased=std::erase_if(m_node, [] (auto & n) { return n->isGrounded();});
  std::cout <<  "Erased "  << erased << std::endl; 
  
  m_incidence=Eigen::MatrixXd::Zero(getNumNodes(),getNumElements());
  for (int j=0;j<getNumElements();j++) {
    for (int i=0;i<getNumNodes();i++) {
      if (getElement(j)->getPin(0)->getNode()==getNode(i)) {
	m_incidence(i,j)=1;
      }
      else if (getElement(j)->getPin(1)->getNode()==getNode(i)) {
	m_incidence(i,j)=-1;
      }
    }
  }
  PathMonger monger(*this);
  m_CMatrix=Eigen::MatrixXd::Zero(monger.getNumPaths(),getNumElements());

  
  
  for (size_t  i=0;i<monger.getNumPaths();i++) {
    for (size_t j=0;j<getNumElements();j++) {
      const Path::Terminal *t=monger.getPath(i).get(getElement(j));
      if (t) {
	if (t->terminal==0) {
	  m_CMatrix(i,j)=1;
	}
	else if (t->terminal==1) {
	  m_CMatrix(i,j)=-1;
	}
	else {
	  throw std::runtime_error("Terminal index " +std::to_string(t->terminal)+ " out of range");
	}
      }
    }
  }
}
 
