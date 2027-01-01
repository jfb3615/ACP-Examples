#include "CIRCUIT/Pin.h"
#include "CIRCUIT/Element.h"
#include "CIRCUIT/Wire.h"
#include "CIRCUIT/Node.h"
#include <sstream>
Pin::Pin(int x, int y):m_x(x),m_y(y) {
}

void Pin::ground() {
  m_grounded=true;
}

bool Pin::isGrounded() const {
  return m_grounded;
}

void Pin::connect(const Element* element, int terminal) {
  ElementConnection connection(element,terminal);
  if (std::find(m_elementConnection.begin(),
		m_elementConnection.end(),
		connection)!=m_elementConnection.end()) {
    std::ostringstream stream;
    stream << "Element "
	   << element->getName()
	   << " connection to terminal "
	   << std::to_string(terminal)
	   << " already exists";
    throw std::runtime_error(stream.str());
  }
  else{
    m_elementConnection.emplace_back(connection);
    element->connect(this, terminal);
  }
}

size_t Pin::getNumElementConnections() const {
  return m_elementConnection.size();
}

ElementConnection Pin::getElementConnections(size_t i) const {
  return m_elementConnection[i];
}

void Pin::connect(const Wire* wire, int terminal) {
  WireConnection connection(wire,terminal);
  if (std::find(m_wireConnection.begin(),
		m_wireConnection.end(),
		connection)!=m_wireConnection.end()) {
    std::ostringstream stream;
    stream << "Wire "
	   << wire->getName()
	   << " connection to terminal "
	   << std::to_string(terminal)
	   << " already exists";
    throw std::runtime_error(stream.str());
  }
  else{
    m_wireConnection.emplace_back(connection);
    wire->connect(this, terminal);
  }
}

size_t Pin::getNumWireConnections() const {
  return m_wireConnection.size();
}

WireConnection Pin::getWireConnection(size_t i) const {
  return m_wireConnection[i];
}

const Node * Pin::getNode() const {
  return m_node;
}

void Pin::setNode(const Node * node) {
  m_node=node;
}
std::pair<double,double> Pin::getPoint() const {
  return std::make_pair(m_x,m_y);
}
