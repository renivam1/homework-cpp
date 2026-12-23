#include "Polygon.hpp"
#include <algorithm>

bool Polygon::IsConvex() const {
    size_t n = verts.size();
    if(n < 3) {
        return false;
    }
    bool pos = false;
    bool neg = false;
    for(size_t i = 0; i < n; i++) {
        const Point& a = verts[i];
        const Point& b = verts[(i + 1) % n];
        const Point& c = verts[(i + 2) % n];
        double cross = Vec(a, b) % Vec(b, c);
        if(cross > 0) {
            pos = true;
        } else if(cross < 0) {
            neg = true;
        }
        if(pos && neg) {
            return false;
        }
    }
    return true;
}

double Polygon::Perimeter() const {
    double p = 0.0;
    size_t n = verts.size();
    for(size_t i = 0; i < n; i++) {
        const Point& a = verts[i];
        const Point& b = verts[(i + 1) % n];
        p += Distance(a, b);
    }
    return p;
}

double Polygon::Area() const {
    double s = 0.0;
    size_t n = verts.size();
    const Point o;
    for(size_t i = 0; i < n; i++) {
        const Point& a = verts[i];
        const Point& b = verts[(i + 1) % n];
        s += Vec(o, a) % Vec(o, b);
    }
    return std::abs(s) / 2;
}

bool Polygon::check(const std::vector<Point>& seq1, const std::vector<Point>& seq2) const {
    size_t n = seq1.size();
    for(size_t shift = 0; shift < n; shift++) {
        bool match = true;
        for(size_t i = 0; i < n; i++) {
            const Point& a = seq1[i];
            const Point& b = seq2[(i + shift) % n];
            if(a != b) {
                match = false;
                break;
            }
        }
        if(match) {
            return true;
        }
    }
    return false;
}

bool Polygon::isCyclicShift(const std::vector<Point>& seq1, const std::vector<Point>& seq2) const {
    auto computeSignature = [](const std::vector<Point>& verts) {
        size_t n = verts.size();
        std::vector<std::pair<double, double>> sig(n);
        for (size_t i = 0; i < n; i++) {
            sig[i] = {
                Distance2(verts[i], verts[(i + 1) % n]),
                Distance2(verts[i], verts[(i + 2) % n])
            };
        }
        return sig;
    };
    auto sig1 = computeSignature(seq1);
    auto sig2 = computeSignature(seq2);
    if (check(sig1, sig2)) {
        return true;
    }
    size_t n = verts.size();
    std::vector<Point> seq2_rev(n);
    seq2_rev[0] = seq2[0];
    for (size_t i = 1; i < n; i++) {
        seq2_rev[i] = seq2[n - i];
    }
    auto sig2_rev = computeSignature(seq2_rev);
    return check(sig1, sig2_rev);
}

bool Polygon::isEqual(const Shape& other) const {
    const Polygon* other_ptr = dynamic_cast<const Polygon*>(&other);
    if(!other_ptr) {
        return false;
    }
    if(verts.size() != other_ptr->verts.size()) {
        return false;
    }
    if(check(verts, other_ptr->verts)) {
        return true;
    }
    std::vector<Point> verts_rev = other_ptr->verts;
    std::reverse(verts_rev.begin(), verts_rev.end());
    return check(verts, verts_rev);
}

bool Polygon::check(const std::vector<std::pair<double, double>>& sig1,
        const std::vector<std::pair<double, double>>& sig2) const {
    size_t n = sig1.size();
    for(size_t shift = 0; shift < n; shift++) {
        bool match = true;
        for(size_t i = 0; i < n; i++) {
            const std::pair<double, double>& a = sig1[i];
            const std::pair<double, double>& b = sig2[(i + shift) % n];
            if(!pairEqual(a, b)) {
                match = false;
                break;
            }
        }
        if(match) {
            return true;
        }
    }
    return false;
}

bool Polygon::IsCongruentTo(const Shape& other) const {
    const Polygon* other_ptr = dynamic_cast<const Polygon*>(&other);
    if(!other_ptr) {
        return false;
    }
    if(verts.size() != other_ptr->verts.size()) {
        return false;
    }
    return isCyclicShift(verts, other_ptr->verts);
}

bool Polygon::IsSimilarTo(const Shape& other) const {
    const Polygon* other_ptr =  dynamic_cast<const Polygon*>(&other);
    if(!other_ptr) {
        return false;
    }
    if(verts.size() != other_ptr->verts.size()) {
        return false;
    }
    size_t n = verts.size();
    auto computeNormalizedSignature = [](const std::vector<Point>& verts) {
        size_t n = verts.size();
        std::vector<double> D(n), E(n);
        double maxD = 0;
        
        for (size_t i = 0; i < n; i++) {
            D[i] = Distance2(verts[i], verts[(i + 1) % n]);
            E[i] = Distance2(verts[i], verts[(i + 2) % n]);
            maxD = std::max(maxD, D[i]);
        }
        
        std::vector<std::pair<double, double>> sig(n);
        for (size_t i = 0; i < n; i++) {
            sig[i] = { D[i] / maxD, E[i] / maxD };
        }
        return sig;
    };
    auto sig1 = computeNormalizedSignature(verts);
    auto sig2 = computeNormalizedSignature(other_ptr->verts);
    if (check(sig1, sig2)) {
        return true;
    }
    std::vector<Point> verts2_rev(n);
    verts2_rev[0] = other_ptr->verts[0];
    for (size_t i = 1; i < n; i++) {
        verts2_rev[i] = other_ptr->verts[n - i];
    }
    auto sig2_rev = computeNormalizedSignature(verts2_rev);
    return check(sig1, sig2_rev);
}

bool Polygon::ContainsPoint(const Point& point) const {
    int n = verts.size();
    for (size_t i = 0; i < n; i++) {
        const Point& p1 = verts[i];
        const Point& p2 = verts[(i + 1) % n];
        double cross = Vec(p1, point) % Vec(p1, p2);
        if (std::abs(cross) < Eps) {
            if (std::min(p1.x, p2.x) - Eps <= point.x && 
                point.x <= std::max(p1.x, p2.x) + Eps &&
                std::min(p1.y, p2.y) - Eps <= point.y && 
                point.y <= std::max(p1.y, p2.y) + Eps) {
                return true;
            }
        }
    }
    bool inside = false;
    for (size_t i = 0; i < n; i++) {
        const Point& p1 = verts[i];
        const Point& p2 = verts[(i + 1) % n];
        if ((p1.y > point.y) != (p2.y > point.y)) {
            double x_intersect = p1.x + (point.y - p1.y) / (p2.y - p1.y) * (p2.x - p1.x);    
            if (point.x < x_intersect) {
                inside = !inside;
            }
        }
    }        
    return inside;
}

void Polygon::Rotate(const Point& center, double angle) {
    double rad = angle * M_PI / 180.0;
    double cos_a = std::cos(rad);
    double sin_a = std::sin(rad);    
    for (auto& p : verts) {
        double dx = p.x - center.x;
        double dy = p.y - center.y;           
        p.x = center.x + dx * cos_a - dy * sin_a;
        p.y = center.y + dx * sin_a + dy * cos_a;
    }
}

void Polygon::Reflect(const Point& center) {
    for (auto& p : verts) {
        p.x = 2.0 * center.x - p.x;
        p.y = 2.0 * center.y - p.y;
    }
}

Point Polygon::ReflectPointAcrossLine(const Point& p, const Line& axis) {
    double a = axis.getA();
    double b = axis.getB(); 
    double val = axis.inc(p);
    double len_sq = axis.len_normal() * axis.len_normal();
    Point result(0, 0);
    result.x = p.x - 2.0 * a * val / len_sq;
    result.y = p.y - 2.0 * b * val / len_sq;    
    return result;
}

void Polygon::Reflect(const Line& axis) {
    for (auto& p : verts) {
        p = ReflectPointAcrossLine(p, axis);
    }
}

void Polygon::Scale(const Point& center, double coefficient) {
    for (auto& p : verts) {
        p.x = center.x + coefficient * (p.x - center.x);
        p.y = center.y + coefficient * (p.y - center.y);
    }
}
