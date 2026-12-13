#include "PointSet.h"

bool normalizePoints(const std::vector<Vec2>& input, NormalizedPoints& output)
{
    if (input.empty()) return false;
    const double n = static_cast<double>(input.size());

    Vec2 mean;
    for (const Vec2& p : input) { mean.x += p.x / n; mean.y += p.y / n; }

    double sxx = 0.0, sxy = 0.0, syy = 0.0;
    for (const Vec2& p : input) {
        const double dx = p.x - mean.x, dy = p.y - mean.y;
        sxx += dx * dx / n;
        sxy += dx * dy / n;
        syy += dy * dy / n;
    }
    // The determinant of the scatter matrix is zero exactly when all points lie on a line.
    const double spread = sxx + syy;
    if (spread <= 0.0 || sxx * syy - sxy * sxy <= 1e-9 * spread * spread) return false;

    output.mean = mean;
    output.scale = std::sqrt(spread);
    output.points.clear();
    for (const Vec2& p : input)
        output.points.push_back(Vec2((p.x - mean.x) / output.scale, (p.y - mean.y) / output.scale));
    return true;
}
