// This class represents a closed loop in a circuit.  It may be used
// in the application of Kirchoff's laws. This presupposes only bipolar
// devices.  Those needing more than that should get a professional
// package. 
#pragma once
#include "CIRCUIT/Circuit.h"
#include <algorithm>

class Path {
  
public:
  
  // Nested class records not only which circuit component but which terminal
  // is connected to the previous component in the path. 
  struct Terminal {
    const Component *component;
    size_t                terminal;
  };
  
  // Add an component to the path. 
  void add(const Component *component,size_t terminal) {
    _componentList.push_back({component,terminal});
  }
  
  // How long is the path? 
  size_t distance() const {
    return _componentList.size();
  }
  
  // Determine whether the path contains an component:
  bool contains(const Component *component) const {
    return std::find_if(_componentList.begin(),_componentList.end(), [ & component] (const Terminal  &t) {return t.component==component;}) !=_componentList.end();
  }
  
  // Get the tail:
  const Terminal & tail () const {
    if (_componentList.empty()) throw std::runtime_error("Error, attempted access on empty path");
    return _componentList.back();
  }
  
  // Get the head? 
  const Terminal & head () const {
    if (_componentList.empty()) throw std::runtime_error("Error, attempted access on empty path");
    return _componentList.front();
  }
  
  // Random access:
  const Terminal & operator[] (int i) const { return _componentList[i];}
  
  // Get by component:
  const Terminal * get(const Component *component) const {
    auto t=std::find_if(_componentList.begin(),_componentList.end(), [& component] (const Terminal & T) {return T.component==component;});
    if (t!=_componentList.end()) return &*t;
    return nullptr;
  }
  
  // Iteration:
  using ConstIterator=std::vector<Terminal>::const_iterator;
  ConstIterator begin() const {return _componentList.begin();}
  ConstIterator end()   const {return _componentList.end();}
  
  
private:
  
  std::vector<Terminal> _componentList;
  
};


class PathMonger{
  
public:
  
  // Get a list of independent closed loops:
  PathMonger(const Circuit & circuit);
  
  // Retrieve the number of independent paths:
  size_t getNumPaths() const {return _pathVector.size();}
  
  // Retreive the i^th path:
  const Path & getPath(int i) const {return _pathVector[i];}
  
  // Iteration:
  using ConstIterator=std::vector<Path>::const_iterator;
  ConstIterator begin() const { return _pathVector.begin();}
  ConstIterator end() const   {return _pathVector.end();}
  
private:
  
  std::vector<Path> _pathVector;
  
  
};

// Routine to obtain a shortest path through the circuit containing
// a specified component.   
Path getOptimalPath(const Circuit & circuit, const Component*component);

