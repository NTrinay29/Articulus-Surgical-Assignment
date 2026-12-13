#include "MyCanvas.h"
#include <iostream>

namespace
{
    const Color kFitColor = { 30, 90, 230 };
    const GLfloat kFitLine = 2.0f;
    const double kPickRadius = 0.4;     // grid units; below 0.5 so a click is never ambiguous
}

MyCanvas::MyCanvas() : _hasCircle(false), _circle() {}

void MyCanvas::display()
{
    clear();
    drawGrid();
    if (_hasCircle) drawCircle(toCanvas(_circle.center), _circle.radius * spacing(), kFitColor, kFitLine);
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;

    // Rounding gives the nearest grid point directly, so no search is needed.
    const Vec2 click = toGrid(Vec2(x, y));
    const Vec2 nearest(std::floor(click.x + 0.5), std::floor(click.y + 0.5));
    if (distance(click, nearest) > kPickRadius) return;

    _grid.toggle(static_cast<int>(nearest.x), static_cast<int>(nearest.y));
    _hasCircle = false; // the old fit no longer matches the selection
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    GridCanvas::onKeyboard(key, x, y);
    switch (key) {
    case 'g': case 'G':
        _hasCircle = fitCircle(_grid.selectedPoints(), _circle);
        if (!_hasCircle) std::cout << "Select at least 3 points that are not in a straight line." << std::endl;
        break;
    case 'c': case 'C':
        _grid.clear();
        _hasCircle = false;
        break;
    default:
        return;
    }
    refresh();
}
