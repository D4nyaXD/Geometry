#pragma once

#include "line.hpp"
#include "point.hpp"

class Shape {
public:
    virtual ~Shape();

    virtual double Perimeter() const = 0;
    virtual double Area() const = 0;

    bool operator==(const Shape& other) const;
    bool operator!=(const Shape& other) const;

    bool IsCongruentTo(const Shape& other) const;
    bool IsSimilarTo(const Shape& other) const;

    virtual bool ContainsPoint(const Point& p) const = 0;

    virtual void Rotate(const Point& c, double a) = 0;
    virtual void Reflect(const Point& c) = 0;
    virtual void Reflect(const Line& l) = 0;
    virtual void Scale(const Point& c, double k) = 0;
};