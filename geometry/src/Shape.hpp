#pragma once

#include "Vec.hpp"
#include "Line.hpp"

class Shape {
public:
    bool operator ==(const Shape& other) const {
        if(this == &other) {
            return true;
        }
        return this->isEqual(other);
    }
    bool operator !=(const Shape& other) const {
        return !(*this == other);
    }

    virtual double Perimeter() const = 0;
    virtual double Area() const = 0;

    virtual bool IsCongruentTo(const Shape& other) const = 0;
    virtual bool IsSimilarTo(const Shape& other) const = 0;
    virtual bool ContainsPoint(const Point& point) const = 0;

    virtual void Rotate(const Point& center, double angle) = 0;
    virtual void Reflect(const Point& center) = 0;
    virtual void Reflect(const Line& axis) = 0;
    virtual void Scale(const Point& center, double coefficient) = 0;

    virtual ~Shape() = default;
protected:
    virtual bool isEqual(const Shape& other) const = 0;
};
