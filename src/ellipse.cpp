#include "ellipse.hpp"

#include <cmath>

namespace {
const double eps = 1e-9;
const double pi = 3.14159265358979323846;

Point rot(const Point& p, const Point& c, double a) {
    double t = a * 3.14159265358979323846 / 180.0;
    double cs = std::cos(t);
    double sn = std::sin(t);
    double x = p.x - c.x;
    double y = p.y - c.y;

    return Point(
        c.x + cs * x - sn * y,
        c.y + sn * x + cs * y
    );
}
}

Ellipse::Ellipse(const Point& a, const Point& b, double s)
    : f1_(a), f2_(b), s_(std::abs(s)) {
    double d = Distance(a, b);

    if (s_ < d) {
        s_ = d;
    }
}

std::pair<Point, Point> Ellipse::Focuses() const {
    return std::make_pair(f1_, f2_);
}

Point Ellipse::Center() const {
    return Point(
        (f1_.x + f2_.x) / 2,
        (f1_.y + f2_.y) / 2
    );
}

double Ellipse::A() const {
    return s_ / 2;
}

double Ellipse::B() const {
    double a = A();
    double c = Distance(f1_, f2_) / 2;
    double q = a * a - c * c;

    return q > 0 ? std::sqrt(q) : 0;
}

double Ellipse::Eccentricity() const {
    double a = A();

    if (a <= eps) {
        return 0;
    }

    return Distance(f1_, f2_) / (2 * a);
}

std::pair<Line, Line> Ellipse::Directrices() const {
    Point c = Center();
    double d = Distance(f1_, f2_);
    double a = A();

    if (d <= eps || a <= eps) {
        Point p{c.x, c.y - 1};
        Point q{c.x, c.y + 1};
        return std::make_pair(Line(p, q), Line(p, q));
    }

    double ux = (f2_.x - f1_.x) / d;
    double uy = (f2_.y - f1_.y) / d;
    double t = a * a / (d / 2);

    Point p1{c.x - t * ux, c.y - t * uy};
    Point p2{c.x + t * ux, c.y + t * uy};

    Point q1{p1.x - uy, p1.y + ux};
    Point q2{p2.x - uy, p2.y + ux};

    return std::make_pair(Line(p1, q1), Line(p2, q2));
}

double Ellipse::Perimeter() const {
    double a = A();

    if (a <= eps) {
        return 0;
    }

    double e = Eccentricity();

    if (e < 0) {
        e = 0;
    }

    if (e > 1) {
        e = 1;
    }

    return 4 * a * std::comp_ellint_2(e);
}

double Ellipse::Area() const {
    return pi * A() * B();
}

bool Ellipse::ContainsPoint(const Point& p) const {
    double a = A();
    double b = B();
    Point c = Center();

    if (a <= eps || b <= eps) {
        return Distance(p, c) <= eps;
    }

    double d = Distance(f1_, f2_);
    double ux = 1;
    double uy = 0;

    if (d > eps) {
        ux = (f2_.x - f1_.x) / d;
        uy = (f2_.y - f1_.y) / d;
    }

    double vx = -uy;
    double vy = ux;

    double dx = p.x - c.x;
    double dy = p.y - c.y;

    double x = dx * ux + dy * uy;
    double y = dx * vx + dy * vy;

    return x * x / (a * a) + y * y / (b * b) <= 1 + eps;
}

void Ellipse::Rotate(const Point& c, double a) {
    f1_ = rot(f1_, c, a);
    f2_ = rot(f2_, c, a);
}

void Ellipse::Reflect(const Point& c) {
    f1_ = Point(2 * c.x - f1_.x, 2 * c.y - f1_.y);
    f2_ = Point(2 * c.x - f2_.x, 2 * c.y - f2_.y);
}

void Ellipse::Reflect(const Line& l) {
    f1_ = l.Mirror(f1_);
    f2_ = l.Mirror(f2_);
}

void Ellipse::Scale(const Point& c, double k) {
    f1_ = Point(
        c.x + k * (f1_.x - c.x),
        c.y + k * (f1_.y - c.y)
    );

    f2_ = Point(
        c.x + k * (f2_.x - c.x),
        c.y + k * (f2_.y - c.y)
    );

    s_ *= std::abs(k);
}