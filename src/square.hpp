#pragma once

#include "circle.hpp"
#include "rectangle.hpp"

class Square : public Rectangle {
public:
    Square(const Point& a, const Point& b);

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};