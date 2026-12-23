#pragma once

#include "Point.hpp"

struct Vec {
    double x;
    double y;

    Vec(const Point& p1, const Point& p2) : x(p2.x - p1.x), y(p2.y - p1.y) {}
    Vec(const Vec& other) : x(other.x), y(other.y) {}
    Vec(double x, double y) : x(x), y(y) {}
};

inline Vec operator +(const Vec& a, const Vec& b) {
    return Vec(a.x + b.x, a.y + b.y);
}

inline Vec operator -(const Vec& a, const Vec& b) {
    return Vec(a.x - b.x, a.y - b.y);
}

inline Vec operator *(const Vec& a, double k) {
    return Vec(a.x * k, a.y * k);
}

inline Vec operator *(double k, const Vec& a) {
    return Vec(a.x * k, a.y * k);
}

inline double operator *(const Vec& a, const Vec& b) {
    return a.x * b.x + a.y * b.y;
}

inline double operator %(const Vec& a, const Vec& b) {
    return a.x * b.y - b.x * a.y;
}
