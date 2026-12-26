#include "point.hpp"

#include <cmath>

namespace {
const double eps = 1e-9;

bool near(double a, double b) {
    return std::abs(a - b) <= eps;
}
}

Point::Point() : x(0), y(0) {
}

Point::Point(double a, double b) : x(a), y(b) {
}

bool operator==(const Point& a, const Point& b) {
    return near(a.x, b.x) && near(a.y, b.y);
}

bool operator!=(const Point& a, const Point& b) {
    return !(a == b);
}

double Distance(const Point& a, const Point& b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}