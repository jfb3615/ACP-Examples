#include "Circuit/Circuit.h"
#include "QatGenericFunctions/FixedConstant.h"
#include <limits>
#include <stdexcept>
#include <utility>
#include <algorithm>

namespace circuit {

CircuitNode& Circuit::addNode(Point position) {
    if (nextNodeId_ == std::numeric_limits<CircuitNode::Id>::max()) {
        throw std::overflow_error("Circuit node ID space is exhausted");
    }

    auto node = std::make_unique<CircuitNode>(nextNodeId_++, position);
    CircuitNode& result = *node;
    nodes_.push_back(std::move(node));
    return result;
}

CircuitElement& Circuit::addElement(std::unique_ptr<CircuitElement> element) {
    if (!element) {
        throw std::invalid_argument("Circuit element must not be null");
    }

    CircuitElement& result = *element;
    elements_.push_back(std::move(element));
    return result;
}

const std::vector<std::unique_ptr<CircuitNode>>& Circuit::nodes() const  {
    return nodes_;
}

const std::vector<std::unique_ptr<CircuitElement>>& Circuit::elements() const  {
    return elements_;
}

  
} // namespace circuit
