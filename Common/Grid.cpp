#include "Grid.h"

Grid::Grid() { clear(); }

bool Grid::contains(int column, int row)
{
    return column >= 0 && column < kSize && row >= 0 && row < kSize;
}

bool Grid::isSelected(int column, int row) const
{
    return contains(column, row) && _selected[row * kSize + column];
}

void Grid::select(int column, int row)
{
    if (contains(column, row)) _selected[row * kSize + column] = true;
}

void Grid::toggle(int column, int row)
{
    if (contains(column, row)) _selected[row * kSize + column] = !_selected[row * kSize + column];
}

void Grid::clear() { _selected.fill(false); }

std::vector<Vec2> Grid::selectedPoints() const
{
    std::vector<Vec2> points;
    for (int row = 0; row < kSize; ++row)
        for (int column = 0; column < kSize; ++column)
            if (isSelected(column, row)) points.push_back(Vec2(column, row));
    return points;
}
