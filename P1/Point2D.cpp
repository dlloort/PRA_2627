#include "Point2D.h"
#include <cmath>

Point2D::Point2D(double x, double y) {   // los valores por defecto solo van en el .h
    this->x = x;
    this->y = y;
}

double Point2D::distance(const Point2D &a, const Point2D &b) {   // "static" solo va en el .h
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

bool Point2D::operator==(const Point2D &other) {
    return x == other.x && y == other.y;
}

bool Point2D::operator!=(const Point2D &other) {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream &out, const Point2D &p) {   // sin "Point2D::" ni "friend"
    out << "(" << p.x << "," << p.y << ")";
    return out;
}
