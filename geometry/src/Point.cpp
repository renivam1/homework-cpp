#include "Point.hpp"

bool Point::operator ==(const Point& other) const {
    return std::abs(x - other.x) <= Eps && std::abs(y - other.y) <= Eps;
}

bool Point::operator !=(const Point& other) const {
    return !(*this == other);
}

Point& Point::operator =(const Point& other) {
    if(this == &other) {
        return *this;
    }
    this->x = other.x;
    this->y = other.y;
    return *this;
}

double Distance2(const Point& a, const Point& b) {
    return (a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y);
}

double Distance(const Point& a, const Point& b) {
    return sqrt(Distance2(a, b));
}
