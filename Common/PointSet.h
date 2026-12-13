#ifndef PointSet_h
#define PointSet_h

#include <vector>
#include "Geometry.h"

//! Points shifted to their centroid and scaled to unit RMS size, for stable fitting.
struct NormalizedPoints
{
    std::vector<Vec2> points;
    Vec2 mean;
    double scale;
};

//! Normalizes the input. Returns false if the points are coincident or collinear.
bool normalizePoints(const std::vector<Vec2>& input, NormalizedPoints& output);

#endif // PointSet_h
