#include "triangle.hpp"

#include <cmath>

namespace {
const double eps = 1e-9;

Circle circ(const Point& a, const Point& b, const Point& c) {
    double d = 2 * (
        a.x * (b.y - c.y) +
        b.x * (c.y - a.y) +
        c.x * (a.y - b.y)
    );

    if (std::abs(d) <= eps) {
        return Circle(a, 0);
    }

    double aa = a.x * a.x + a.y * a.y;
    double bb = b.x * b.x + b.y * b.y;
    double cc = c.x * c.x + c.y * c.y;

    Point o{
        (aa * (b.y - c.y) +
         bb * (c.y - a.y) +
         cc * (a.y - b.y)) / d,
        (aa * (c.x - b.x) +
         bb * (a.x - c.x) +
         cc * (b.x - a.x)) / d
    };

    return Circle(o, Distance(o, a));
}

Point orth(
    const Point& a,
    const Point& b,
    const Point& c,
    const Point& o
) {
    return Point(
        a.x + b.x + c.x - 2 * o.x,
        a.y + b.y + c.y - 2 * o.y
    );
}
}

Triangle::Triangle(const Point& a, const Point& b, const Point& c)
    : Polygon({a, b, c}) {
}

Triangle::Triangle(std::initializer_list<Point> v)
    : Polygon(v) {
}

Triangle::Triangle(const std::vector<Point>& v)
    : Polygon(v) {
}

Circle Triangle::CircumscribedCircle() const {
    return circ(v_[0], v_[1], v_[2]);
}

Circle Triangle::InscribedCircle() const {
    const Point& a = v_[0];
    const Point& b = v_[1];
    const Point& c = v_[2];

    double la = Distance(b, c);
    double lb = Distance(c, a);
    double lc = Distance(a, b);
    double s = la + lb + lc;

    Point p{
        (la * a.x + lb * b.x + lc * c.x) / s,
        (la * a.y + lb * b.y + lc * c.y) / s
    };

    double area = std::abs(
        (b.x - a.x) * (c.y - a.y) -
        (b.y - a.y) * (c.x - a.x)
    ) / 2;

    if (s <= eps) {
        return Circle(p, 0);
    }

    return Circle(p, 2 * area / s);
}

Point Triangle::Centroid() const {
    return Point(
        (v_[0].x + v_[1].x + v_[2].x) / 3,
        (v_[0].y + v_[1].y + v_[2].y) / 3
    );
}

Point Triangle::Orthocenter() const {
    Circle c = CircumscribedCircle();
    return orth(v_[0], v_[1], v_[2], c.Center());
}

Line Triangle::EulerLine() const {
    Circle c = CircumscribedCircle();
    Point o = c.Center();
    Point h = orth(v_[0], v_[1], v_[2], o);

    if (o == h) {
        Point q = v_[0];

        if (q == o) {
            q = Point(o.x + 1, o.y);
        }

        return Line(o, q);
    }

    return Line(o, h);
}

Circle Triangle::NinePointsCircle() const {
    Circle c = CircumscribedCircle();
    Point o = c.Center();
    Point h = orth(v_[0], v_[1], v_[2], o);

    Point m{
        (o.x + h.x) / 2,
        (o.y + h.y) / 2
    };

    return Circle(m, c.Radius() / 2);
}