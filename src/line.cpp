#include "line.hpp"

#include <cmath>

namespace {
const double eps = 1e-9;

bool near(double a, double b) {
    return std::abs(a - b) <= eps;
}
}

Line::Line(const Point& a, const Point& b)
    : a_(a.y - b.y),
      b_(b.x - a.x),
      c_(a.x * b.y - b.x * a.y) {
    Normalize();
}

Line::Line(double k, double b)
    : a_(k), b_(-1), c_(b) {
    Normalize();
}

Line::Line(const Point& p, double k)
    : a_(k), b_(-1), c_(p.y - k * p.x) {
    Normalize();
}

bool Line::operator==(const Line& other) const {
    bool same = near(a_, other.a_) &&
                near(b_, other.b_) &&
                near(c_, other.c_);

    bool opp = near(a_, -other.a_) &&
               near(b_, -other.b_) &&
               near(c_, -other.c_);

    return same || opp;
}

bool Line::operator!=(const Line& other) const {
    return !(*this == other);
}

Point Line::Mirror(const Point& p) const {
    double n = a_ * a_ + b_ * b_;

    if (n <= eps) {
        return p;
    }

    double q = a_ * p.x + b_ * p.y + c_;

    return Point(
        p.x - 2 * q * a_ / n,
        p.y - 2 * q * b_ / n
    );
}

void Line::Normalize() {
    double n = std::hypot(a_, b_);

    if (n <= eps) {
        return;
    }

    a_ /= n;
    b_ /= n;
    c_ /= n;
}

double Distance(const Point& p, const Line& l) {
    return std::abs(
        l.a_ * p.x + l.b_ * p.y + l.c_
    ) / std::hypot(l.a_, l.b_);
}

double Distance(const Line& l, const Point& p) {
    return Distance(p, l);
}