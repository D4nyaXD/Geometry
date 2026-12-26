#pragma once

#include "shape.hpp"

#include <utility>

class Ellipse : public Shape {
public:
    Ellipse(const Point& a, const Point& b, double s);

    std::pair<Point, Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    double Eccentricity() const;
    Point Center() const;

    double A() const;
    double B() const;

    double Perimeter() const override;
    double Area() const override;
    bool ContainsPoint(const Point& p) const override;

    void Rotate(const Point& c, double a) override;
    void Reflect(const Point& c) override;
    void Reflect(const Line& l) override;
    void Scale(const Point& c, double k) override;

private:
    Point f1_;
    Point f2_;
    double s_;
};