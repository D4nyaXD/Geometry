#pragma once

#include "ellipse.hpp"

class Circle : public Ellipse {
public:
    Circle(const Point& c, double r);

    double Radius() const;
};