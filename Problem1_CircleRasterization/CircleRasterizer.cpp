#include "CircleRasterizer.h"
#include <algorithm>

namespace
{
    int nearestIndex(double value) { return static_cast<int>(std::floor(value + 0.5)); }

    //! Visits each grid line crossing the two arcs that run mostly across it, and picks
    //! the point on that line closest to each arc. With transposed = false the lines are
    //! columns (top and bottom arcs); with true they are rows (left and right arcs).
    void sweep(const Vec2& center, double radius, bool transposed, Grid& grid)
    {
        const double along = transposed ? center.y : center.x;
        const double across = transposed ? center.x : center.y;
        const double reach = radius / std::sqrt(2.0);   // where the arcs meet, at 45 degrees
        // Clamp as doubles first so that huge radii cannot overflow an int.
        const int first = nearestIndex(std::max(0.0, along - reach));
        const int last = nearestIndex(std::min(Grid::kSize - 1.0, along + reach));

        for (int line = first; line <= last; ++line) {
            const double offset = line - along;
            const double height = std::sqrt(std::max(0.0, radius * radius - offset * offset));
            const int hits[2] = { nearestIndex(across - height), nearestIndex(across + height) };
            for (int i = 0; i < 2; ++i) {
                if (transposed) grid.select(hits[i], line);
                else grid.select(line, hits[i]);
            }
        }
    }
}

RasterResult rasterizeCircle(const Vec2& center, double radius, Grid& grid)
{
    grid.clear();
    RasterResult result = { false, 0.0, 0.0 };
    if (radius <= 0.0) return result;

    sweep(center, radius, false, grid);
    sweep(center, radius, true, grid);

    const std::vector<Vec2> points = grid.selectedPoints();
    for (size_t i = 0; i < points.size(); ++i) {
        const double d = distance(center, points[i]);
        result.innerRadius = i == 0 ? d : std::min(result.innerRadius, d);
        result.outerRadius = std::max(result.outerRadius, d);
    }
    result.hasPoints = !points.empty();
    return result;
}
