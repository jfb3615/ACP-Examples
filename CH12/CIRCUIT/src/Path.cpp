#include "CIRCUIT/Circuit.h"
#include "CIRCUIT/Path.h"
#include <unordered_map>
#include <limits>
std::size_t root(std::vector<std::size_t>& parents, std::size_t index) {
  while (parents[index] != index) {
        parents[index] = parents[parents[index]];
        index = parents[index];
    }
    return index;
}

size_t countLoops(const Circuit & model) {
  
  // agglomerate connected pins connected to the first pin presented. 
  auto rootPin = [](std::vector<std::size_t>& parents, std::size_t index) {
    while (parents[index] != index) {
      parents[index] = parents[parents[index]];
      index = parents[index];
    }
    return index;
  };
  
  std::unordered_map<const Pin*, std::size_t> indices;
  indices.reserve(model.getNumPins());
  for (std::size_t i = 0; i < model.getNumPins(); ++i) {
    indices.emplace(model.getPin(i), i);
  }
  std::vector<std::size_t> parents(model.getNumPins());
  for (std::size_t i = 0; i < parents.size(); ++i) {
    parents[i] = i;
  }
  std::size_t independentLoops = 0;
  for (int c=0;c<model.getNumComponents();c++) {
    const Component *component=model.getComponent(c);
    if (component->getNumTerminals() != 2 || !component->getPin(0) ||
	!component->getPin(1)) {
      std::cerr << "each component must connect to exactly two pins" << std::endl;
      return 0;
    }
    std::size_t first = rootPin(parents, indices.at(component->getPin(0)));
    std::size_t second = rootPin(parents, indices.at(component->getPin(1)));
    if (first == second) {
      ++independentLoops;
    } else {
      parents[first] = second;
    }
  }
  for (size_t c=0;c<model.getNumComponents();c++) {
    const Component *component = model.getComponent(c);
    int rn=rootPin(parents,indices.at(component->getPin(0)));
  }
  return independentLoops;
}


// Recursive routine:
// Look at the end of the path:
// For each direction:
// Check if the path connects back to the original, if so add that option to the path and return.
// Otherwise check all of the other paths for their distance.
// Choose the shortest.


size_t getOptimalPath(Path & path, const Circuit & circuit) {
  Path::Terminal homeTerminal=path.head();
  Path::Terminal lastTerminal=path.tail();
  std::vector<Path> exploratoryPaths;
  for (size_t c=0;c<circuit.getNumComponents();c++) {

    const Component *e=circuit.getComponent(c);
    // Do not consider any component already present:
    if (path.contains(e)) continue;
    
    if (e->getPin(0)==lastTerminal.component->getPin(lastTerminal.terminal)) {
      Path newPath=path;
      newPath.add(e,1);
      exploratoryPaths.push_back(newPath);
    }
    if (e->getPin(1)==lastTerminal.component->getPin(lastTerminal.terminal)) {
      Path newPath=path;
      newPath.add(e,0);
      exploratoryPaths.push_back(newPath);
    }
  }
  size_t shortestSize=std::numeric_limits<size_t>::max();
  if (exploratoryPaths.empty()) return shortestSize; 
  for (Path & p : exploratoryPaths) {
    size_t otherEnd=(p.tail().terminal)%2;
    if (p.tail().component->getPin(otherEnd)==homeTerminal.component->getPin(0)) { // Path has closed
      path=p;
      return path.distance();
    }
    else {
      size_t size=getOptimalPath(p,circuit);
      if (size<shortestSize) {
	shortestSize=size;
	path=p;
      }
    }
  }
  return shortestSize;
}

Path getOptimalPath(const Circuit & circuit, const Component*component) {
  Path p;
  p.add(component,1);
  getOptimalPath(p,circuit);
  return p;  
}

PathMonger::PathMonger(const Circuit & circuit) {
  // Empty?  There are no paths:
  if (circuit.getNumComponents()==0) return;
  
  // Loop over all circuit components.  Choose the first component that
  // has not previously been included in a loop. Find the optimal loop
  // for that component. Repeat until all circuit components are included
  // in at least one loop.
  
  bool working{true};
  while (working)  {
    working=false;
    for (size_t c=0;c<circuit.getNumComponents();c++) {
      const Component *e=circuit.getComponent(c);
      const Component *selectedComponent{nullptr};
      bool exclude{false};
      for (const Path & p: _pathVector) {
	if (p.contains(e)) {
	  exclude=true;
	  break;
	}
      }
      if (!exclude) {
	selectedComponent=e;
	_pathVector.emplace_back(getOptimalPath(circuit,selectedComponent));
	working=true;
	break;
      }
    }
  }
}

