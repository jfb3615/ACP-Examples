#ifndef PIN_H
#define PIN_H
#include "CIRCUIT/Connection.h"
#include <vector>
#include <memory>
class Element;
class Wire;
using ElementConnection=Connection<Element>;
using WireConnection=Connection<Wire>;
class Component;
class Node;
class Pin {


public:

  /**
   * Constructor.  x and y are positions in the diagram in pixel units.
   */
  Pin(int x, int y);

  /**
   * Access x and y positions
   */
  std::pair<double,double> getPoint() const;

  // Copy forbidden; move permitted:
  Pin (const Pin & )           =delete;
  Pin (Pin &&)                 =default;
  Pin & operator=(const Pin & )=delete;
  Pin & operator=(Pin &&)      =default;

  /**
   * Connect the terminal of an element.  The element remembers and can navigate to the pin.
   */
  void connect(const Element* element, int terminal);
  
  /**
   * Connect the terminal of an element.  The element remembers and can navigate to the pin.
   */
  void connect(const Wire* wire, int terminal);
  
  /**
   * Get the number of direct connections to this pin.
   */
  size_t getNumWireConnections() const;
  
  /**
   * Get the ith connection to this pin.
   */
  WireConnection getWireConnection(size_t i) const;

    /**
   * Get the number of direct connections to this pin.
   */
  size_t getNumElementConnections() const;
  
  /**
   * Get the ith connection to this pin.
   */
  ElementConnection getElementConnections(size_t i) const;

  /**
   * Gets the node to which this pin is connected.  If no node is
   * connected, one is always generated. At the time the node is
   * generated, all elements connected directly or indirectly to this
   * pin are are collected into the node, which is then locked against
   * further modification. Therefore getNode() should not be called
   * until circuit configuration is complete; i.e. until all elements
   * and wires are connected via pins.
   */
  const Node * getNode() const;

  void  setNode(const Node *);

  void ground();
  bool isGrounded() const;
  
private:
  
  int m_x{0};
  int m_y{0}; 
  std::vector<ElementConnection>         m_elementConnection;
  std::vector<WireConnection>            m_wireConnection;
  const Node                            *m_node{};
  bool                                   m_grounded{false};
};

#endif
