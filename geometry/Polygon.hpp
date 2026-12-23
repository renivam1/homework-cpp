#pragma once

#include "Shape.hpp"
#include <vector>

class Polygon : public Shape {
private:
    std::vector<Point> verts;

    bool check(const std::vector<Point>& seq1, const std::vector<Point>& seq2) const;
    bool isCyclicShift(const std::vector<Point>& seq1, const std::vector<Point>& seq2) const;
    bool pairEqual (const std::pair<double, double>& a, const std::pair<double, double>& b) const {
            return std::abs(a.first - b.first) < Eps && std::abs(a.second - b.second) < Eps;
        };
    bool check(
        const std::vector<std::pair<double, double>>& sig1,
        const std::vector<std::pair<double, double>>& sig2) const;
    static Point ReflectPointAcrossLine(const Point& p, const Line& axis);
public:
    Polygon(const std::vector<Point>& verts) : verts(verts) {}
    Polygon(std::initializer_list<Point> verts) : verts(verts) {}

    size_t VerticesCount() const {
        return verts.size();
    }
    const std::vector<Point>& GetVertices() const {
        return verts;
    }
    bool IsConvex() const;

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