#include "Square.hpp"

Circle Square::CircumscribedCircle() const {
    Point center = Center();
    const auto& v = GetVertices();
    double r = Distance(center, v[0]);
    return Circle(center, r);
}

Circle Square::InscribedCircle() const {
    Point center = Center();
    const auto& v = GetVertices();
    double side = Distance(v[0], v[1]);
    double r = side / 2;
    return Circle(center, r);
}
