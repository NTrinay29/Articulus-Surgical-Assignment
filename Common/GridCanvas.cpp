#include "GridCanvas.h"
#include <algorithm>

namespace
{
    const Color kGray = { 160, 160, 160 };
    const Color kBlue = { 30, 90, 230 };
    const unsigned char kEscapeKey = 27;
}

void GridCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == kEscapeKey) std::exit(0);
}

double GridCanvas::spacing() const
{
    // One spacing of margin on every side; the same scale on both axes keeps circles round.
    return std::max(1u, std::min(_width, _height)) / double(Grid::kSize + 1);
}

Vec2 GridCanvas::origin() const
{
    const double halfExtent = spacing() * (Grid::kSize - 1) / 2.0;
    return Vec2(_width / 2.0 - halfExtent, _height / 2.0 - halfExtent);
}

Vec2 GridCanvas::toCanvas(const Vec2& p) const
{
    return Vec2(origin().x + p.x * spacing(), origin().y + p.y * spacing());
}

Vec2 GridCanvas::toGrid(const Vec2& p) const
{
    return Vec2((p.x - origin().x) / spacing(), (p.y - origin().y) / spacing());
}

void GridCanvas::drawGrid()
{
    for (int row = 0; row < Grid::kSize; ++row)
        for (int column = 0; column < Grid::kSize; ++column)
            drawPoint(toCanvas(Vec2(column, row)), _grid.isSelected(column, row) ? kBlue : kGray);
}
