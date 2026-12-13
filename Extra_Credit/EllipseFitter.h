#ifndef EllipseFitter_h
#define EllipseFitter_h

#include <vector>
#include "Geometry.h"

struct Ellipse
{
    Vec2 center;
    double radiusX, radiusY;    //!< Semi-axes.
    double angle;               //!< Rotation of the radiusX axis, radians.
};

//! Least-squares fit constrained to ellipses. Needs 5+ non-collinear points.
bool fitEllipse(const std::vector<Vec2>& points, Ellipse& ellipse);

#endif // EllipseFitter_h
