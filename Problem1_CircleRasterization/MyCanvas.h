#ifndef MyCanvas_h
#define MyCanvas_h

#include "GridCanvas.h"
#include "CircleRasterizer.h"

//! Problem 1: click and drag to define a circle, release to rasterize it.
class MyCanvas : public GridCanvas
{
public:
    MyCanvas();
    void display() override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    bool _dragging;
    Vec2 _center;           //!< Grid units, never snapped to a point.
    double _radius;         //!< Grid units.
    RasterResult _result;
};

#endif // MyCanvas_h
