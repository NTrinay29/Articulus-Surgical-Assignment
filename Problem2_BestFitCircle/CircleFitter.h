#ifndef CircleFitter_h
#define CircleFitter_h

#include <vector>
#include "Geometry.h"

struct Circle
{
    Vec2 center;
    double radius;
};

//! Circle minimizing the sum of squared radial distances. Needs 3+ non-collinear points.
bool fitCircle(const std::vector<Vec2>& points, Circle& circle);

#endif // CircleFitter_h
