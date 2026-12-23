#pragma once

#include "Rectangle.hpp"
#include "Circle.hpp"

class Square : public Rectangle {
public:
    Square(const Point& p1, const Point& p2) : Rectangle(p1, p2, 1) {}

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};
