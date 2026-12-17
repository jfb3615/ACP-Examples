#pragma once

#include <cstdint>


struct Point {
    double x{};
    double y{};
};

class Pin {
public:
    using Id = std::uint64_t;

    Pin(Id id, Point position = {});

    Id id() const ;
    Point position() const ;
    void setPosition(Point position) ;

private:
    Id id_;
    Point position_;
};

