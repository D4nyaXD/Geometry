#include "vector.hpp"

#include <cmath>

Vector::Vector() : x(0), y(0) {
}

Vector::Vector(double a, double b) : x(a), y(b) {
}

Vector::Vector(const Point& a, const Point& b)
    : x(b.x - a.x), y(b.y - a.y) {
}

Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y);
}

Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y);
}

Vector operator-(const Vector& a) {
    return Vector(-a.x, -a.y);
}

Vector operator*(const Vector& a, double k) {
    return Vector(a.x * k, a.y * k);
}

Vector operator*(double k, const Vector& a) {
    return Vector(a.x * k, a.y * k);
}

double Dot(const Vector& a, const Vector& b) {
    return a.x * b.x + a.y * b.y;
}

double Cross(const Vector& a, const Vector& b) {
    return a.x * b.y - a.y * b.x;
}

double Len(const Vector& a) {
    return std::hypot(a.x, a.y);
}