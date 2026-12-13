#ifndef GridCanvas_h
#define GridCanvas_h

#include "Canvas.h"
#include "Grid.h"

//! Behaviour shared by both programs: the grid, grid/canvas mapping and ESC to quit.
class GridCanvas : public Canvas
{
public:
    void onKeyboard(unsigned char key, int x, int y) override;

protected:
    double spacing() const;                     //!< Pixels per grid unit.
    Vec2 toCanvas(const Vec2& gridPoint) const;
    Vec2 toGrid(const Vec2& canvasPoint) const;
    void drawGrid();

    Grid _grid;

private:
    Vec2 origin() const;                        //!< Canvas position of grid point (0, 0).
};

#endif // GridCanvas_h
