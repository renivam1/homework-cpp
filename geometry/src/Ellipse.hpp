#pragma once

#include "Shape.hpp"

class Ellipse : public Shape {
private:
    Point center;
    Point f1;
    Point f2;
    double a;
    double b;
    double angle;

    static Point ReflectPointAcrossLine(const Point& p, const Line& axis);
public:
    Ellipse(const Point& f1, const Point& f2, double sum);
    Ellipse(const Point& center, double a, double b, double angle = 0.0);

    std::pair<Point,Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    double Eccentricity() const;
    Point Center() const;

    double Perimeter() const override;
    double Area() const override;

    bool isEqual(const Shape& other) const override;
    bool IsCongruentTo(const Shape& other) const override;
    bool IsSimilarTo(const Shape& other) const override;
    bool ContainsPoint(const Point& point) const override;

    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;
};
