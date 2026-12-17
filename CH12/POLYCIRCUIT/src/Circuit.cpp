#include "Circuit/Circuit.h"
#include "QatGenericFunctions/FixedConstant.h"
#include <limits>
#include <stdexcept>
#include <utility>
#include <algorithm>


Pin& Circuit::addPin(Point position) {
    if (nextPinId_ == std::numeric_limits<Pin::Id>::max()) {
        throw std::overflow_error("Circuit pin ID space is exhausted");
    }

    auto pin = std::make_unique<Pin>(nextPinId_++, position);
    Pin& result = *pin;
    pins_.push_back(std::move(pin));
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

const std::vector<std::unique_ptr<Pin>>& Circuit::pins() const  {
    return pins_;
}

const std::vector<std::unique_ptr<CircuitElement>>& Circuit::elements() const  {
    return elements_;
}


