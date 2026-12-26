#pragma once

#include "shape.hpp"

#include <cstddef>
#include <initializer_list>
#include <vector>

class Polygon : public Shape {
public:
    Polygon();
    Polygon(const std::vector<Point>& v);
    Polygon(std::initializer_list<Point> v);

    std::size_t VerticesCount() const;
    const std::vector<Point>& GetVertices() const;
    bool IsConvex() const;

    double Perimeter() const override;
    double Area() const override;
    bool ContainsPoint(const Point& p) const override;

    void Rotate(const Point& c, double a) override;
    void Reflect(const Point& c) override;
    void Reflect(const Line& l) override;
    void Scale(const Point& c, double k) override;

protected:
    std::vector<Point> v_;
};