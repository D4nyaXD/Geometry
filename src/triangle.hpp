#pragma once

#include "circle.hpp"
#include "line.hpp"
#include "polygon.hpp"

#include <initializer_list>
#include <vector>

class Triangle : public Polygon {
public:
    Triangle(const Point& a, const Point& b, const Point& c);
    Triangle(std::initializer_list<Point> v);
    Triangle(const std::vector<Point>& v);

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
    Point Centroid() const;
    Point Orthocenter() const;
    Line EulerLine() const;
    Circle NinePointsCircle() const;
};