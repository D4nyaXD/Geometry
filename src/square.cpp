#include "square.hpp"

Square::Square(const Point& a, const Point& b)
    : Rectangle(a, b, 1) {
}

Circle Square::CircumscribedCircle() const {
    return Circle(Center(), Distance(v_[0], v_[2]) / 2);
}

Circle Square::InscribedCircle() const {
    return Circle(Center(), Distance(v_[0], v_[1]) / 2);
}