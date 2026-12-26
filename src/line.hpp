#pragma once

#include "point.hpp"

class Line {
public:
    Line(const Point& a, const Point& b);
    Line(double k, double b);
    Line(const Point& p, double k);

    bool operator==(const Line& other) const;
    bool operator!=(const Line& other) const;

    Point Mirror(const Point& p) const;

    friend double Distance(const Point& p, const Line& l);
    friend double Distance(const Line& l, const Point& p);

private:
    double a_;
    double b_;
    double c_;

    void Normalize();
};

double Distance(const Point& p, const Line& l);
double Distance(const Line& l, const Point& p);