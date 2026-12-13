#include "CircleFitter.h"
#include "LinearSystem.h"
#include "PointSet.h"

namespace
{
    const size_t kMinPoints = 3;
    const int kMaxIterations = 100;

    double cost(const std::vector<Vec2>& points, const Circle& c)
    {
        double sum = 0.0;
        for (const Vec2& p : points) {
            const double e = distance(p, c.center) - c.radius;
            sum += e * e;
        }
        return sum;
    }

    //! Linear least squares on x^2 + y^2 + Ax + By + C = 0.
    bool algebraicFit(const std::vector<Vec2>& points, Circle& circle)
    {
        Matrix3 m = Matrix3();
        Vector3 v = Vector3(), s = Vector3();
        for (const Vec2& p : points) {
            const Vector3 row = { { p.x, p.y, 1.0 } };
            const double target = -(p.x * p.x + p.y * p.y);
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) m[i][j] += row[i] * row[j];
                v[i] += row[i] * target;
            }
        }
        if (!solve3x3(m, v, s)) return false;
        circle.center = Vec2(-s[0] / 2.0, -s[1] / 2.0);
        const double squared = circle.center.x * circle.center.x + circle.center.y * circle.center.y - s[2];
        if (squared <= 0.0) return false;
        circle.radius = std::sqrt(squared);
        return true;
    }

    //! Levenberg-Marquardt refinement of the true geometric error. The algebraic fit
    //! tends to shrink circles when the points cover only a short arc.
    void refine(const std::vector<Vec2>& points, Circle& circle)
    {
        double damping = 1e-3;
        double best = cost(points, circle);
        for (int iteration = 0; iteration < kMaxIterations; ++iteration) {
            Matrix3 jtj = Matrix3();
            Vector3 jte = Vector3(), step = Vector3();
            for (const Vec2& p : points) {
                const double d = distance(p, circle.center);
                if (d == 0.0) continue;
                const Vector3 j = { { (circle.center.x - p.x) / d, (circle.center.y - p.y) / d, -1.0 } };
                const double e = d - circle.radius;
                for (int r = 0; r < 3; ++r) {
                    for (int c = 0; c < 3; ++c) jtj[r][c] += j[r] * j[c];
                    jte[r] -= j[r] * e;
                }
            }
            for (int i = 0; i < 3; ++i) jtj[i][i] *= 1.0 + damping;
            if (!solve3x3(jtj, jte, step)) return;

            Circle trial = circle;
            trial.center.x += step[0];
            trial.center.y += step[1];
            trial.radius += step[2];
            const double trialCost = cost(points, trial);
            if (trialCost < best && trial.radius > 0.0) {
                circle = trial;
                best = trialCost;
                damping /= 10.0;
            }
            else {
                damping *= 10.0;
                if (damping > 1e8) return;
            }
        }
    }
}

bool fitCircle(const std::vector<Vec2>& points, Circle& circle)
{
    NormalizedPoints data;
    if (points.size() < kMinPoints || !normalizePoints(points, data)) return false;
    if (!algebraicFit(data.points, circle)) return false;
    refine(data.points, circle);

    circle.center = Vec2(data.mean.x + data.scale * circle.center.x,
                         data.mean.y + data.scale * circle.center.y);
    circle.radius *= data.scale;
    return std::isfinite(circle.center.x) && std::isfinite(circle.center.y) && std::isfinite(circle.radius);
}
