#ifndef Grid_h
#define Grid_h

#include <array>
#include <vector>
#include "Geometry.h"

//! Logical 20x20 grid. Point (column, row) sits at logical coordinates (column, row).
class Grid
{
public:
    static const int kSize = 20;

    Grid();
    static bool contains(int column, int row);
    bool isSelected(int column, int row) const;
    void select(int column, int row);   //!< Ignores positions outside the grid.
    void toggle(int column, int row);   //!< Ignores positions outside the grid.
    void clear();
    std::vector<Vec2> selectedPoints() const;

private:
    std::array<bool, kSize * kSize> _selected;
};

#endif // Grid_h
