#pragma once
#include "Eigen/Dense"
#include "CIRCUIT/Component.h"
#include "CIRCUIT/BipolarElement.h"
#include "CIRCUIT/Wire.h"
#include "CIRCUIT/Pin.h"
#include "CIRCUIT/Node.h"

#include <memory>
#include <vector>

  
class Circuit {
public:

  Circuit() = default;
  
  // Copy and assign are turned off.  Move operations allowed:
  Circuit(const Circuit&) = delete;
  Circuit& operator=(const Circuit&) = delete;
  Circuit(Circuit&&)  = default;
  Circuit& operator=(Circuit&&)  = default;
  
  // Add connection pin to the circuit
  void addPin(Pin * pin);
   
  // Add an element to the circuit. Circuit owns element. 
  void addElement(BipolarElement *element);

  // Add a wire to the circuit:
  void addWire(Wire * wire);

  // Create nodes
  void createNodes();

  //
  // Accessors:
  //
  size_t getNumPins() const;
  size_t getNumElements() const;
  size_t getNumWires() const;
  size_t getNumComponents() const;
  size_t getNumNodes() const;

  // Readonly access:
  const Pin              * getPin(size_t iPin)             const;
  const BipolarElement   * getElement(size_t iElement)     const;
  const Wire             * getWire(size_t iWire)           const;
  const Component        * getComponent(size_t iComponent) const;
  const Node             * getNode(size_t iNode)           const;

  // Read/write access:
  Pin               * getPin(size_t iPin)             ;
  BipolarElement   * getElement(size_t iElement)     ;
  Wire              * getWire(size_t iWire)           ;
  Component         * getComponent(size_t iComponent) ;
  Node              * getNode(size_t iNode)           ;

  const Eigen::MatrixXd & getIncidenceMatrix() const;
  const Eigen::MatrixXd & getCMatrix() const;
private:

  std::vector <Pin *>                      m_pin;
  std::vector <BipolarElement *>          m_element;
  std::vector <Wire *>                     m_wire;
  std::vector <std::unique_ptr<Node>>      m_node;

  mutable Eigen::MatrixXd                  m_incidence;
  mutable Eigen::MatrixXd                  m_CMatrix;
  
};

#include "Circuit.icc"
