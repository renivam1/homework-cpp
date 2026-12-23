#include "Line.hpp"


Line::Line(const Point& p1, const Point& p2) {
    a = p1.y - p2.y;
    b = p2.x - p1.x;
    c = -a*p1.x - b*p1.y;
}

Line::Line(double a, double c) : a(a), c(c) {
    b = -1;
}

Line::Line(const Point& p, double a) : a(a) {
    b = -1;
    c = p.y - a*p.x;
}

bool Line::operator==(const Line& other) const {
    auto[an, bn, cn] = normalize();
    auto[an_other, bn_other, cn_other] = other.normalize();
    return std::abs(an - an_other) < Eps && std::abs(bn - bn_other) < Eps && std::abs(cn - cn_other) < Eps;
}

bool Line::operator!=(const Line& other) const {
    return !(*this == other);
}

double Distance(const Point& p, const Line& l) {
    return std::abs(l.inc(p) / l.len_normal());
}

double Distance(const Line& l, const Point& p) {
    return std::abs(l.inc(p) / l.len_normal());
}
