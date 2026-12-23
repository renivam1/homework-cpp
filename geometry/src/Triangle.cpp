#include "Triangle.hpp"

Point Triangle::Circumcenter() const {
    const auto& v = GetVertices();
    double x1 = v[0].x, y1 = v[0].y;
    double x2 = v[1].x, y2 = v[1].y;
    double x3 = v[2].x, y3 = v[2].y;
    double d = 2.0 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
    double ux = ((x1*x1 + y1*y1) * (y2 - y3)
               + (x2*x2 + y2*y2) * (y3 - y1)
               + (x3*x3 + y3*y3) * (y1 - y2)) / d;
    double uy = ((x1*x1 + y1*y1) * (x3 - x2)
               + (x2*x2 + y2*y2) * (x1 - x3)
               + (x3*x3 + y3*y3) * (x2 - x1)) / d;
    return Point(ux, uy);
}

Circle Triangle::CircumscribedCircle() const {
    Point o = Circumcenter();
    const auto& v = GetVertices();
    double R = Distance(o, v[0]);
    return Circle(o, R);
}

Circle Triangle::InscribedCircle() const {
    const auto& v = GetVertices();
    double a = Distance(v[1], v[2]);
    double b = Distance(v[0], v[2]);
    double c = Distance(v[0], v[1]);
    Point i(
        (a * v[0].x + b * v[1].x + c * v[2].x) / (a + b + c),
        (a * v[0].y + b * v[1].y + c * v[2].y) / (a + b + c)
    );
    double r = Area() / ((a + b + c) / 2.0);
    return Circle(i, r);
}

Point Triangle::Centroid() const {
    const auto& v = GetVertices();
    return Point(
        (v[0].x + v[1].x + v[2].x) / 3.0,
        (v[0].y + v[1].y + v[2].y) / 3.0
    );
}

Point Triangle::Orthocenter() const {
    const auto& v = GetVertices();
    Point o = Circumcenter();
    return Point(
        v[0].x + v[1].x + v[2].x - 2.0 * o.x,
        v[0].y + v[1].y + v[2].y - 2.0 * o.y
    );
}

Line Triangle::EulerLine() const {
    return Line(Circumcenter(), Orthocenter());
}

Circle Triangle::NinePointsCircle() const {
    Point o = Circumcenter();
    Point h = Orthocenter();
    Point n((o.x + h.x) / 2.0, (o.y + h.y) / 2.0);
    const auto& v = GetVertices();
    double R = Distance(o, v[0]);
    return Circle(n, R / 2);
}
