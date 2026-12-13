#include "MyCanvas.h"

namespace
{
    const Color kCircleColor = { 30, 90, 230 };
    const Color kBoundColor = { 220, 30, 30 };
    const GLfloat kThickLine = 4.0f;
    const GLfloat kThinLine = 1.0f;
}

MyCanvas::MyCanvas() : _dragging(false), _radius(0.0), _result() {}

void MyCanvas::display()
{
    clear();
    drawGrid();
    if (_radius > 0.0) {
        const Vec2 center = toCanvas(_center);
        drawCircle(center, _radius * spacing(), kCircleColor, kThickLine);
        if (_result.hasPoints) {
            drawCircle(center, _result.innerRadius * spacing(), kBoundColor, kThinLine);
            drawCircle(center, _result.outerRadius * spacing(), kBoundColor, kThinLine);
        }
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) return;

    if (state == GLUT_DOWN) {
        _grid.clear();
        _result = RasterResult();
        _center = toGrid(Vec2(x, y));
        _radius = 0.0;
        _dragging = true;
    }
    else if (_dragging) {
        _radius = distance(_center, toGrid(Vec2(x, y)));
        _result = rasterizeCircle(_center, _radius, _grid);
        _dragging = false;
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (!_dragging) return;
    _radius = distance(_center, toGrid(Vec2(x, y)));
    refresh();
}
