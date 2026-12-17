#include "Circuit/Pin.h"

Pin::Pin(Id id, Point position)
    : id_(id), position_(position) {}

Pin::Id Pin::id() const  {
    return id_;
}

Point Pin::position() const  {
    return position_;
}

void Pin::setPosition(Point position)  {
    position_ = position;
}

