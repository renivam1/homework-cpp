#pragma once

#include "Polygon.hpp"

class Rectangle : public Polygon {
private:
    static std::vector<Point> computeVertices(const Point& p1, const Point& p2, double ratio);
public:
    Rectangle(const Point& p1, const Point& p2, double ratio) : Polygon(computeVertices(p1, p2, ratio)) {}

    Point Center() const;
    std::pair<Line, Line> Diagonals() const;
};
