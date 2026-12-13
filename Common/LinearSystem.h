#ifndef LinearSystem_h
#define LinearSystem_h

#include <algorithm>
#include <array>
#include <cmath>

typedef std::array<double, 3> Vector3;
typedef std::array<Vector3, 3> Matrix3;

//! Solves a * x = b by Gaussian elimination with partial pivoting.
//! Returns false if the matrix is numerically singular.
inline bool solve3x3(Matrix3 a, Vector3 b, Vector3& x)
{
    const double kMinPivot = 1e-12;
    for (int col = 0; col < 3; ++col) {
        int pivot = col;
        for (int row = col + 1; row < 3; ++row)
            if (std::fabs(a[row][col]) > std::fabs(a[pivot][col])) pivot = row;
        if (std::fabs(a[pivot][col]) < kMinPivot) return false;
        std::swap(a[col], a[pivot]);
        std::swap(b[col], b[pivot]);
        for (int row = col + 1; row < 3; ++row) {
            const double factor = a[row][col] / a[col][col];
            for (int k = col; k < 3; ++k) a[row][k] -= factor * a[col][k];
            b[row] -= factor * b[col];
        }
    }
    for (int row = 2; row >= 0; --row) {
        double sum = b[row];
        for (int k = row + 1; k < 3; ++k) sum -= a[row][k] * x[k];
        x[row] = sum / a[row][row];
    }
    return true;
}

#endif // LinearSystem_h
