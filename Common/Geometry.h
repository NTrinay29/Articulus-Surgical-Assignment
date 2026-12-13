#ifndef Geometry_h
#define Geometry_h

#include <cmath>

//! 2D point, used in both canvas (pixel) space and logical grid space.
struct Vec2
{
    double x, y;
    Vec2() : x(0.0), y(0.0) {}
    Vec2(double px, double py) : x(px), y(py) {}
};

inline double distance(const Vec2& a, const Vec2& b)
{
    return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

#endif // Geometry_h
