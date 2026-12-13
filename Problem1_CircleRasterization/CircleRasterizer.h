#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include "Grid.h"

//! Result of rasterizing a circle, in grid units.
struct RasterResult
{
    bool hasPoints;
    double innerRadius, outerRadius;
};

//! Selects the grid points that best represent the circle and returns their radial bounds.
RasterResult rasterizeCircle(const Vec2& center, double radius, Grid& grid);

#endif // CircleRasterizer_h
