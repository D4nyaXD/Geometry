#include "polygon.hpp"

#include <cmath>

namespace {
const double eps = 1e-9;

double cr(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - b.y) -
           (b.y - a.y) * (c.x - b.x);
}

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

Polygon::Polygon() = default;

Polygon::Polygon(const std::vector<Point>& v) : v_(v) {
}

Polygon::Polygon(std::initializer_list<Point> v) : v_(v) {
}

std::size_t Polygon::VerticesCount() const {
    return v_.size();
}

const std::vector<Point>& Polygon::GetVertices() const {
    return v_;
}

bool Polygon::IsConvex() const {
    std::size_t n = v_.size();

    if (n < 3) {
        return false;
    }

    bool pos = false;
    bool neg = false;

    for (std::size_t i = 0; i < n; ++i) {
        double z = cr(
            v_[i],
            v_[(i + 1) % n],
            v_[(i + 2) % n]
        );

        if (std::abs(z) <= eps) {
            return false;
        }

        if (z > 0) {
            pos = true;
        } else {
            neg = true;
        }
    }

    return pos != neg;
}

double Polygon::Perimeter() const {
    double s = 0;
    std::size_t n = v_.size();

    for (std::size_t i = 0; i < n; ++i) {
        s += Distance(v_[i], v_[(i + 1) % n]);
    }

    return s;
}

double Polygon::Area() const {
    double s = 0;
    std::size_t n = v_.size();

    for (std::size_t i = 0; i < n; ++i) {
        std::size_t j = (i + 1) % n;
        s += v_[i].x * v_[j].y - v_[j].x * v_[i].y;
    }

    return std::abs(s) / 2;
}

bool Polygon::ContainsPoint(const Point& p) const {
    if (v_.empty()) {
        return false;
    }

    std::size_t n = v_.size();

    for (std::size_t i = 0; i < n; ++i) {
        const Point& a = v_[i];
        const Point& b = v_[(i + 1) % n];

        double dx = b.x - a.x;
        double dy = b.y - a.y;
        double len = std::hypot(dx, dy);

        if (len <= eps) {
            if (p == a) {
                return true;
            }
            continue;
        }

        double t = ((p.x - a.x) * dx + (p.y - a.y) * dy) /
                   (len * len);

        if (t < 0) {
            t = 0;
        }

        if (t > 1) {
            t = 1;
        }

        Point q{a.x + t * dx, a.y + t * dy};

        if (Distance(p, q) <= eps) {
            return true;
        }
    }

    bool in = false;

    for (std::size_t i = 0, j = n - 1; i < n; j = i++) {
        bool c1 = v_[i].y > p.y;
        bool c2 = v_[j].y > p.y;

        if (c1 != c2) {
            double x = v_[i].x +
                       (p.y - v_[i].y) *
                       (v_[j].x - v_[i].x) /
                       (v_[j].y - v_[i].y);

            if (p.x < x) {
                in = !in;
            }
        }
    }

    return in;
}

void Polygon::Rotate(const Point& c, double a) {
    for (Point& p : v_) {
        p = rot(p, c, a);
    }
}

void Polygon::Reflect(const Point& c) {
    for (Point& p : v_) {
        p = Point(2 * c.x - p.x, 2 * c.y - p.y);
    }
}

void Polygon::Reflect(const Line& l) {
    for (Point& p : v_) {
        p = l.Mirror(p);
    }
}

void Polygon::Scale(const Point& c, double k) {
    for (Point& p : v_) {
        p = Point(
            c.x + k * (p.x - c.x),
            c.y + k * (p.y - c.y)
        );
    }
}