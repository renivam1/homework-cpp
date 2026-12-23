#pragma once

#include "Polygon.hpp"
#include "Circle.hpp"

class Triangle : public Polygon {
private:
    Point Circumcenter() const;
public:
    Triangle(const Point& a, const Point& b, const Point& c) : Polygon({a, b, c}) {}

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
    Point Centroid() const;
    Point Orthocenter() const;
    Line EulerLine() const;
    Circle NinePointsCircle() const;
};
