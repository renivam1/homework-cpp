#pragma once

#include <math.h>
#include "Point.hpp"

class Line {
private:
    double a;
    double b;
    double c;

    struct args {
        double a;
        double b;
        double c;
    };

    args normalize() const {
        double an = a/len_normal();
        double bn = b/len_normal();
        double cn = c/len_normal();
        if(an < -Eps || std::abs(an) < Eps && bn < -Eps) {
            an *= -1;
            bn *= -1;
            cn *= -1;
        }
        return {an, bn, cn};
    }

public:
    Line(const Point& p1, const Point& p2);
    Line(double a, double c);
    Line(const Point& p, double a);

    double len_normal2() const {
        return a*a + b*b;
    }
    double len_normal() const {
        return sqrt(len_normal2());
    }
    double inc(const Point& p) const {
        return a * p.x + b * p.y + c;
    }
    double getA() const {
        return a;
    }
    double getB() const {
        return b;
    }
    double getAngle() const {
        return std::atan2(-a, b);
    }

    bool operator ==(const Line& other) const;
    bool operator !=(const Line& other) const;
};

double Distance(const Point& p, const Line& l);
double Distance(const Line& l, const Point& p);
