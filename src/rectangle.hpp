#pragma once

#include "polygon.hpp"

#include <utility>

class Rectangle : public Polygon {
public:
    Rectangle(const Point& a, const Point& b, double k);

    Point Center() const;
    std::pair<Line, Line> Diagonals() const;
};