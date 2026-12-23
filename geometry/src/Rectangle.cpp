#include "Rectangle.hpp"

std::vector<Point> Rectangle::computeVertices(const Point& p1, const Point& p2, double ratio) {
    double d = Distance(p1, p2);
    double mx = (p1.x + p2.x) / 2.0;
    double my = (p1.y + p2.y) / 2.0;
    double theta = std::atan2(p2.y - p1.y, p2.x - p1.x);
    double alpha = std::atan(1.0 / ratio);
    double angle_p3 = (ratio >= 1.0) ? (theta - 2 * alpha) : (theta + 2 * alpha);
    double half_diag = d / 2.0;
    
    Point p3;
    p3.x = mx + half_diag * std::cos(angle_p3);
    p3.y = my + half_diag * std::sin(angle_p3);
    
    Point p4;
    p4.x = mx - half_diag * std::cos(angle_p3);
    p4.y = my - half_diag * std::sin(angle_p3);

    double cross = Vec(p1, p3) % Vec(p1, p4);
    if (cross > 0) {
        return {p1, p3, p2, p4};
    } else {
        return {p1, p4, p2, p3};
    }
}

Point Rectangle::Center() const {
    return Point(
        (GetVertices()[0].x + GetVertices()[2].x) / 2.0,
        (GetVertices()[0].y + GetVertices()[2].y) / 2.0
    );
}

std::pair<Line, Line> Rectangle::Diagonals() const {
    Line diag1(GetVertices()[0], GetVertices()[2]);
    Line diag2(GetVertices()[1], GetVertices()[3]);
    return {diag1, diag2};
}
