#pragma once

#include "Ellipse.hpp"

class Circle : public Ellipse {
private:
    double r;
public:
    Circle(const Point& center, double r) : Ellipse(center, r, r), r(r) {}

    double Radius() const {
        return r;
    }
};
