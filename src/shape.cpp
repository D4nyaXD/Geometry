#include "shape.hpp"

#include "ellipse.hpp"
#include "polygon.hpp"
#include "algorithm"
#include <cmath>
#include <cstddef>
#include <utility>
#include <vector>

namespace {
const double eps = 1e-9;

bool near(double a, double b) {
    return std::abs(a - b) <= eps;
}

bool lessPoint(const Point& a, const Point& b) {
    if (a.x < b.x) {
        return true;
    }

    if (b.x < a.x) {
        return false;
    }

    return a.y < b.y;
}

bool has(const std::vector<Point>& v, const Point& p) {
    auto it = std::lower_bound(
        v.begin(),
        v.end(),
        p.x - eps,
        [](const Point& q, double x) {
            return q.x < x;
        }
    );

    for (; it != v.end() && it->x <= p.x + eps; ++it) {
        if (*it == p) {
            return true;
        }
    }

    return false;
}

bool sameSet(const std::vector<Point>& a, const std::vector<Point>& b) {
    std::vector<Point> x = a;
    std::vector<Point> y = b;

    std::sort(x.begin(), x.end(), lessPoint);
    std::sort(y.begin(), y.end(), lessPoint);

    for (const Point& p : x) {
        if (!has(y, p)) {
            return false;
        }
    }

    for (const Point& p : y) {
        if (!has(x, p)) {
            return false;
        }
    }

    return true;
}

bool fit(
    const std::vector<Point>& p,
    const std::vector<Point>& q,
    bool sim
) {
    std::size_t n = p.size();

    if (n != q.size()) {
        return false;
    }

    if (n == 0) {
        return true;
    }

    if (n == 1) {
        return p[0] == q[0];
    }

    std::size_t i1 = 1;

    while (i1 < n && Distance(p[0], p[i1]) <= eps) {
        ++i1;
    }

    if (i1 == n) {
        return sameSet(p, q);
    }

    double lp = Distance(p[0], p[i1]);

    double ux = (p[i1].x - p[0].x) / lp;
    double uy = (p[i1].y - p[0].y) / lp;
    double vx = -uy;
    double vy = ux;

    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            if (i == j) {
                continue;
            }

            double lq = Distance(q[i], q[j]);

            if (lq <= eps) {
                continue;
            }

            double k = lq / lp;

            if (!sim && !near(k, 1)) {
                continue;
            }

            double wx = (q[j].x - q[i].x) / lq;
            double wy = (q[j].y - q[i].y) / lq;
            double zx = -wy;
            double zy = wx;

            for (int s = 0; s < 2; ++s) {
                double m = s == 0 ? 1 : -1;
                bool ok = true;
                std::vector<bool> used(n, false);

                for (std::size_t t = 0; t < n; ++t) {
                    double dx = p[t].x - p[0].x;
                    double dy = p[t].y - p[0].y;

                    double a = dx * ux + dy * uy;
                    double b = dx * vx + dy * vy;

                    Point r{
                        q[i].x + k * (a * wx + m * b * zx),
                        q[i].y + k * (a * wy + m * b * zy)
                    };

                    bool found = false;

                    for (std::size_t u = 0; u < n; ++u) {
                        if (!used[u] && r == q[u]) {
                            used[u] = true;
                            found = true;
                            break;
                        }
                    }

                    if (!found) {
                        ok = false;
                        break;
                    }
                }

                if (ok) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool eq(const Ellipse& a, const Ellipse& b) {
    std::pair<Point, Point> x = a.Focuses();
    std::pair<Point, Point> y = b.Focuses();

    bool f = (x.first == y.first && x.second == y.second) ||
             (x.first == y.second && x.second == y.first);

    return f && near(a.A(), b.A());
}

bool cong(const Ellipse& a, const Ellipse& b) {
    return near(a.A(), b.A()) && near(a.B(), b.B());
}

bool sim(const Ellipse& a, const Ellipse& b) {
    return near(a.A() * b.B(), b.A() * a.B());
}
}

Shape::~Shape() = default;

bool Shape::operator==(const Shape& other) const {
    const Polygon* p = dynamic_cast<const Polygon*>(this);

    if (p != nullptr) {
        const Polygon* q = dynamic_cast<const Polygon*>(&other);
        return q != nullptr &&
               sameSet(p->GetVertices(), q->GetVertices());
    }

    const Ellipse* e = dynamic_cast<const Ellipse*>(this);

    if (e != nullptr) {
        const Ellipse* q = dynamic_cast<const Ellipse*>(&other);
        return q != nullptr && eq(*e, *q);
    }

    return false;
}
bool Shape::operator!=(const Shape& other) const {
    return !(*this == other);
}

bool Shape::IsCongruentTo(const Shape& other) const {
    const Polygon* p = dynamic_cast<const Polygon*>(this);

    if (p != nullptr) {
        const Polygon* q = dynamic_cast<const Polygon*>(&other);
        return q != nullptr &&
               fit(p->GetVertices(), q->GetVertices(), false);
    }

    const Ellipse* e = dynamic_cast<const Ellipse*>(this);

    if (e != nullptr) {
        const Ellipse* q = dynamic_cast<const Ellipse*>(&other);
        return q != nullptr && cong(*e, *q);
    }

    return false;
}

bool Shape::IsSimilarTo(const Shape& other) const {
    const Polygon* p = dynamic_cast<const Polygon*>(this);

    if (p != nullptr) {
        const Polygon* q = dynamic_cast<const Polygon*>(&other);
        return q != nullptr &&
               fit(p->GetVertices(), q->GetVertices(), true);
    }

    const Ellipse* e = dynamic_cast<const Ellipse*>(this);

    if (e != nullptr) {
        const Ellipse* q = dynamic_cast<const Ellipse*>(&other);
        return q != nullptr && sim(*e, *q);
    }

    return false;
}