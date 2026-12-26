#include "circle.hpp"

#include <cmath>

Circle::Circle(const Point& c, double r)
    : Ellipse(c, c, 2 * std::abs(r)) {
}

double Circle::Radius() const {
    return A();
}