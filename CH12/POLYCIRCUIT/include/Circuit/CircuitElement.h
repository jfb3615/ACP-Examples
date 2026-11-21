#pragma once

#include "Circuit/CircuitNode.h"

#include <QatGenericFunctions/AbsFunction.h>

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace circuit {
  
  class CircuitElement {
  public:
    
    //  Constructor: 
    CircuitElement(const std::string & name, std::size_t terminalCount);
    
    //  Virtual Destructor
    virtual ~CircuitElement() = default;
    
    // Name:
    const std::string& name() const ;
    
    // Number Of terminals
    std::size_t terminalCount() const ;
    
    // Read/write access to the terminal:
    CircuitNode* terminal(std::size_t index);
    
    // Readonly access to the terminal for const objects
    const CircuitNode* terminal(std::size_t index) const;
    
    // Make a connection:
    void connectTerminal(std::size_t index, CircuitNode& node);
    
    // Brack a connection:
    void disconnectTerminal(std::size_t index);
    
    // Gives the current to voltage characteristics
    virtual std::unique_ptr<const Genfun::AbsFunction> currentFromVoltage(Genfun::GENFUNCTION V, double V0 = 0.0) const;
    
    // Gives the voltage to current characteristics
    virtual std::unique_ptr<const Genfun::AbsFunction> voltageFromCurrent(Genfun::GENFUNCTION I, double I0 = 0.0) const;

    // Explicit dependence on time (e.g. current sources)
    virtual const Genfun::AbsFunction *currentVsTime() const;
    
    // Explicit dependence on time (e.g. voltage sources)
    virtual const Genfun::AbsFunction *voltageVsTime() const;


    //------------------------------------------------------------------------------
    // The following is for decoding the way in which the circuit symbol is rendered:
    //------------------------------------------------------------------------------

    // Code for symbol drawing
    enum SymbolSegmentType { POLYLINE, ELLIPSE, CUBIC};
    
    // Symbol.  These give x and y positions (pixels) of polylines, ellipses, and
    // cubic splines.  Together with the "symbolTypeAndNumber" contain information
    // used to render an image in some system of visualization such as Qt/QImage.
    virtual const std::vector<std::pair<double,double>> & symbol() const;
    
    // Code for symbol drawing.  Type, and number of coords.  Polylines have arbitrary length.
    // Ellipses require two pairs of numbers.  Cubics required three pairs. 
    virtual const std::vector<std::pair<SymbolSegmentType, size_t>> & symbolTypeAndNumber() const;
    
  private:
    
    CircuitElement(const CircuitElement&) = delete;
    CircuitElement& operator=(const CircuitElement&) = delete;
    
    std::string name_;                      // Name of the element (eg. R1, C2, L3..)
    std::vector<CircuitNode*> terminals_;   // List of the terminals 
  };
  
} // namespace circuit
