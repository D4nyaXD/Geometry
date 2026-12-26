#include "rectangle.hpp"

#include <cmath>
#include <vector>

namespace {
std::vector<Point> make(const Point& a, const Point& b, double k) {

    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double q = 1 + k * k;
    double u = k * k / q;
    double w = k / q;
    double s = k <= 1 ? 1 : -1;

    Point p{
        a.x + u * dx - s * w * dy,
        a.y + u * dy + s * w * dx
    };

    Point r{
        a.x + (1 - u) * dx + s * w * dy,
        a.y + (1 - u) * dy - s * w * dx
    };

    return std::vector<Point>{a, p, b, r};
}
}

Rectangle::Rectangle(const Point& a, const Point& b, double k)
    : Polygon(make(a, b, k)) {
}

Point Rectangle::Center() const {
    return Point(
        (v_[0].x + v_[2].x) / 2,
        (v_[0].y + v_[2].y) / 2
    );
}

std::pair<Line, Line> Rectangle::Diagonals() const {
    return std::make_pair(
        Line(v_[0], v_[2]),
        Line(v_[1], v_[3])
    );
}