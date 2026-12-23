#include "Ellipse.hpp"

Ellipse::Ellipse(const Point& f1, const Point& f2, double sum) {
    this->f1 = f1;
    this->f2 = f2;
    center.x = (f1.x + f2.x) / 2.0;
    center.y = (f1.y + f2.y) / 2.0;
    double c = Distance(f1, f2) / 2;
    a = sum / 2;
    b = sqrt(a*a - c*c);
    angle = std::atan2(f2.y - f1.y, f2.x - f1.x);
}

Ellipse::Ellipse(const Point& center, double a, double b, double angle) : center(center),
    a(a), b(b), angle(angle) {
        double c = sqrt(a*a - b*b);
        double sin_a = std::sin(angle);
        double cos_a = std::cos(angle);
        f1.x = center.x - c * cos_a;
        f1.y = center.y - c * sin_a;
        f2.x = center.x + c * cos_a;
        f2.y = center.y + c * sin_a;
    }

std::pair<Point,Point> Ellipse::Focuses() const {
    return {f1, f2};
}

std::pair<Line, Line> Ellipse::Directrices() const {
    double c = sqrt(a*a - b*b);
    double e = c / a;
    double d = a / e;
    double cos_a = std::cos(angle);
    double sin_a = std::sin(angle);
    Point p1_right;
    p1_right.x = center.x + d * cos_a;
    p1_right.y = center.y + d * sin_a;

    Point p1_shift;
    p1_shift.x = p1_right.x - sin_a;
    p1_shift.y = p1_right.y + cos_a;
    
    Point p2_left;
    p2_left.x = center.x - d * cos_a;
    p2_left.y = center.y - d * sin_a;
    
    Point p2_shift;
    p2_shift.x = p2_left.x - sin_a;
    p2_shift.y = p2_left.y + cos_a;
    
    Line dir1(p1_right, p1_shift);
    Line dir2(p2_left, p2_shift);
    return {dir1, dir2};
}

double Ellipse::Eccentricity() const {
    double c = std::sqrt(a* a - b*b);
    return c / a;
}

Point Ellipse::Center() const {
    return center;
}

double Ellipse::Perimeter() const {
    double e = Eccentricity();
    return 4.0 * a * std::comp_ellint_2(e);
}

double Ellipse::Area() const {
    return M_PI * a * b;
}

bool Ellipse::isEqual(const Shape& other) const {
    const Ellipse* other_ptr = dynamic_cast<const Ellipse*>(&other);
    if(!other_ptr) {
        return false;
    }
    if(center != other_ptr->center) {
        return false;
    }
    bool axesMatchDirect = std::abs(a - other_ptr->a) < Eps && std::abs(b - other_ptr->b) < Eps;
    bool axesMatchSwapped = std::abs(a - other_ptr->b) < Eps && std::abs(b - other_ptr->a) < Eps;
    if (!axesMatchDirect && !axesMatchSwapped) {
        return false;
    }
    if(abs(a - b) < Eps) {
        return true;
    }

    auto normalizeAngle = [](double ang) {
            ang = std::fmod(ang, M_PI);
            if (ang < 0) ang += M_PI;
            return ang;
        };
    
    double ang1 = normalizeAngle(angle);
    double ang2 = normalizeAngle(other_ptr->angle);
    if(axesMatchDirect) {
        return std::abs(ang1 - ang2) < Eps;
    } else {
        double diff = std::abs(ang1 - ang2);
        return std::abs(diff - M_PI / 2.0) < Eps || std::abs(std::abs(diff - M_PI) - M_PI / 2.0) < Eps;
    }
}

bool Ellipse::IsCongruentTo(const Shape& other) const {
    const Ellipse* other_ptr = dynamic_cast<const Ellipse*>(&other);
    if(!other_ptr) {
        return false;
    }
    bool axesMatchDirect = std::abs(a - other_ptr->a) < Eps && std::abs(b - other_ptr->b) < Eps;
    bool axesMatchSwapped = std::abs(a - other_ptr->b) < Eps && std::abs(b - other_ptr->a) < Eps;
    return axesMatchDirect || axesMatchSwapped;
}

bool Ellipse::IsSimilarTo(const Shape& other) const {
    const Ellipse* other_ptr = dynamic_cast<const Ellipse*>(&other);
    if(!other_ptr) {
        return false;
    }
    if (std::isnan(a) || std::isnan(b) || 
        std::isnan(other_ptr->a) || std::isnan(other_ptr->b)) {
        return false;
    }
    double a1 = std::max(a, b);
    double b1 = std::min(a, b);
    double a2 = std::max(other_ptr->a, other_ptr->b);
    double b2 = std::min(other_ptr->a, other_ptr->b);
    return std::abs(a1 / b1 - a2 / b2) < Eps;
}

bool Ellipse::ContainsPoint(const Point& point) const {
    double dx = point.x - center.x;
    double dy = point.y - center.y;    
    double cos_angle = std::cos(-angle);
    double sin_angle = std::sin(-angle);    
    double x_rotated = dx * cos_angle - dy * sin_angle;
    double y_rotated = dx * sin_angle + dy * cos_angle;    
    double value = (x_rotated * x_rotated) / (a*a) + 
                   (y_rotated * y_rotated) / (b*b);        
    return value <= 1.0 + Eps;
}

void Ellipse::Rotate(const Point& center, double angle) {
    double rad = angle * M_PI / 180.0;
    double cos_a = std::cos(rad);
    double sin_a = std::sin(rad);
    double dx = this->center.x - center.x;
    double dy = this->center.y - center.y;
    this->center.x = center.x + dx * cos_a - dy * sin_a;
    this->center.y = center.y + dx * sin_a + dy * cos_a;
    angle += rad;
    angle = std::fmod(angle, 2 * M_PI);
}

void Ellipse::Reflect(const Point& center) {
    this->center.x = 2.0 * center.x - this->center.x;
    this->center.y = 2.0 * center.y - this->center.y;     
    angle += M_PI;
    angle = std::fmod(angle, 2 * M_PI);
}

Point Ellipse::ReflectPointAcrossLine(const Point& p, const Line& axis) {
    double a = axis.getA();
    double b = axis.getB(); 
    double val = axis.inc(p);
    double len_sq = axis.len_normal() * axis.len_normal();
    Point result(0, 0);
    result.x = p.x - 2.0 * a * val / len_sq;
    result.y = p.y - 2.0 * b * val / len_sq;    
    return result;
}

void Ellipse::Reflect(const Line& axis) {
    center = ReflectPointAcrossLine(center, axis);    
    double axis_angle = axis.getAngle();     
    angle = 2.0 * axis_angle - angle;
}

void Ellipse::Scale(const Point& center, double coefficient) {
    this->center.x = center.x + coefficient * (this->center.x - center.x);
    this->center.y = center.y + coefficient * (this->center.y - center.y);    
    double k = std::abs(coefficient);
    a *= k;
    b *= k;
}
