// Minimizes the algebraic error of a*x^2 + b*xy + c*y^2 + d*x + e*y + f = 0 subject to
// 4ac - b^2 = 1 (Fitzgibbon's constraint, which only ellipses satisfy), splitting the
// quadratic and linear unknowns (the Halir-Flusser formulation) for numerical stability.
#include "EllipseFitter.h"
#include "LinearSystem.h"
#include "PointSet.h"

namespace
{
    const size_t kMinPoints = 5;

    //! Real roots of det(m - x*I) = 0. Returns the number of roots written.
    int realEigenvalues(const Matrix3& m, double roots[3])
    {
        // x^3 + a x^2 + b x + c = 0
        const double a = -(m[0][0] + m[1][1] + m[2][2]);
        const double b = m[0][0] * m[1][1] - m[0][1] * m[1][0] + m[0][0] * m[2][2]
                       - m[0][2] * m[2][0] + m[1][1] * m[2][2] - m[1][2] * m[2][1];
        const double c = -(m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
                         - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
                         + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]));
        const double q = (a * a - 3.0 * b) / 9.0;
        const double r = (2.0 * a * a * a - 9.0 * a * b + 27.0 * c) / 54.0;

        if (r * r < q * q * q) {            // three distinct real roots: trigonometric form
            const double pi = std::acos(-1.0);
            const double theta = std::acos(r / std::sqrt(q * q * q));
            for (int k = 0; k < 3; ++k)
                roots[k] = -2.0 * std::sqrt(q) * std::cos((theta + 2.0 * pi * k) / 3.0) - a / 3.0;
            return 3;
        }
        const double s = std::sqrt(std::max(0.0, r * r - q * q * q));
        const double big = (r > 0 ? -1.0 : 1.0) * std::pow(std::fabs(r) + s, 1.0 / 3.0);
        const double small = big != 0.0 ? q / big : 0.0;
        roots[0] = big + small - a / 3.0;
        roots[1] = -0.5 * (big + small) - a / 3.0;      // covers a repeated root
        return 2;
    }

    //! Null vector of (m - value*I): the largest cross product of two of its rows.
    Vector3 eigenvector(Matrix3 m, double value)
    {
        for (int i = 0; i < 3; ++i) m[i][i] -= value;
        Vector3 best = Vector3();
        double bestLength = 0.0;
        for (int i = 0; i < 3; ++i) {
            const Vector3& u = m[i];
            const Vector3& v = m[(i + 1) % 3];
            const Vector3 w = { { u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0] } };
            const double length = w[0] * w[0] + w[1] * w[1] + w[2] * w[2];
            if (length > bestLength) { best = w; bestLength = length; }
        }
        return best;
    }

    //! Finds the conic coefficients quad = {a, b, c} and lin = {d, e, f}.
    bool solveConic(const std::vector<Vec2>& points, Vector3& quad, Vector3& lin)
    {
        Matrix3 s1 = Matrix3(), s2 = Matrix3(), s3 = Matrix3(), t = Matrix3(), m = Matrix3(), reduced = Matrix3();
        for (const Vec2& p : points) {
            const Vector3 q = { { p.x * p.x, p.x * p.y, p.y * p.y } };
            const Vector3 l = { { p.x, p.y, 1.0 } };
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j) {
                    s1[i][j] += q[i] * q[j];
                    s2[i][j] += q[i] * l[j];
                    s3[i][j] += l[i] * l[j];
                }
        }
        // t = -s3^-1 * s2^T, so that lin = t * quad.
        for (int col = 0; col < 3; ++col) {
            const Vector3 rhs = { { -s2[col][0], -s2[col][1], -s2[col][2] } };
            Vector3 x = Vector3();
            if (!solve3x3(s3, rhs, x)) return false;
            for (int row = 0; row < 3; ++row) t[row][col] = x[row];
        }
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                m[i][j] = s1[i][j] + s2[i][0] * t[0][j] + s2[i][1] * t[1][j] + s2[i][2] * t[2][j];
        // Multiply by the inverse of the constraint matrix.
        for (int j = 0; j < 3; ++j) {
            reduced[0][j] = m[2][j] / 2.0;
            reduced[1][j] = -m[1][j];
            reduced[2][j] = m[0][j] / 2.0;
        }
        double values[3];
        const int count = realEigenvalues(reduced, values);
        bool found = false;
        double bestError = 0.0;
        for (int k = 0; k < count; ++k) {
            const Vector3 v = eigenvector(reduced, values[k]);
            const double constraint = 4.0 * v[0] * v[2] - v[1] * v[1];
            if (constraint <= 0.0) continue;    // not an ellipse
            double error = 0.0;
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j) error += v[i] * m[i][j] * v[j];
            error /= constraint;
            if (!found || error < bestError) { quad = v; bestError = error; found = true; }
        }
        for (int i = 0; i < 3; ++i)
            lin[i] = t[i][0] * quad[0] + t[i][1] * quad[1] + t[i][2] * quad[2];
        return found;
    }
}

bool fitEllipse(const std::vector<Vec2>& points, Ellipse& ellipse)
{
    NormalizedPoints data;
    Vector3 quad = Vector3(), lin = Vector3();
    if (points.size() < kMinPoints || !normalizePoints(points, data)) return false;
    if (!solveConic(data.points, quad, lin)) return false;

    const double a = quad[0], b = quad[1], c = quad[2];
    const double d = lin[0], e = lin[1], f = lin[2];
    const double det = b * b - 4.0 * a * c;
    const double x0 = (2.0 * c * d - b * e) / det;
    const double y0 = (2.0 * a * e - b * d) / det;
    const double f0 = f + (d * x0 + e * y0) / 2.0;          // conic value at the center
    const double half = std::sqrt((a - c) * (a - c) + b * b) / 2.0;
    const double squaredX = -f0 / ((a + c) / 2.0 + half);
    const double squaredY = -f0 / ((a + c) / 2.0 - half);
    if (!(squaredX > 0.0 && squaredY > 0.0)) return false;  // also rejects NaN

    ellipse.center = Vec2(data.mean.x + data.scale * x0, data.mean.y + data.scale * y0);
    ellipse.radiusX = data.scale * std::sqrt(squaredX);
    ellipse.radiusY = data.scale * std::sqrt(squaredY);
    ellipse.angle = 0.5 * std::atan2(b, a - c);
    return std::isfinite(ellipse.radiusX) && std::isfinite(ellipse.radiusY);
}
