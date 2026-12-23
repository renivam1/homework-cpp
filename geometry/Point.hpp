#pragma once

#include <math.h>

const double Eps = 1e-9;

struct Point {
    double x;
    double y;

    Point(double x = 0.0, double y = 0.0) : x(x), y(y) {}
    Point(const Point& other) : x(other.x), y(other.y) {}
    bool operator ==(const Point& other) const;
    bool operator !=(const Point& other) const;
    Point& operator =(const Point& other);
};

double Distance(const Point& a, const Point& b);
double Distance2(const Point& a, const Point& b);

