#pragma once

#include "point.hpp"

struct Vector {
    double x;
    double y;

    Vector();
    Vector(double a, double b);
    Vector(const Point& a, const Point& b);
};

Vector operator+(const Vector& a, const Vector& b);
Vector operator-(const Vector& a, const Vector& b);
Vector operator-(const Vector& a);
Vector operator*(const Vector& a, double k);
Vector operator*(double k, const Vector& a);

double Dot(const Vector& a, const Vector& b);
double Cross(const Vector& a, const Vector& b);
double Len(const Vector& a);