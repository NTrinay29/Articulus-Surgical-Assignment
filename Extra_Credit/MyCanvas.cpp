#include "MyCanvas.h"
#include <iostream>

namespace
{
    const Color kFitColor = { 30, 90, 230 };
    const GLfloat kFitLine = 2.0f;
    const double kPickRadius = 0.4;     // grid units; below 0.5 so a click is never ambiguous
}

MyCanvas::MyCanvas() : _hasEllipse(false), _ellipse() {}

void MyCanvas::display()
{
    clear();
    drawGrid();
    if (_hasEllipse)
        drawEllipse(toCanvas(_ellipse.center), _ellipse.radiusX * spacing(),
                    _ellipse.radiusY * spacing(), _ellipse.angle, kFitColor, kFitLine);
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;

    const Vec2 click = toGrid(Vec2(x, y));
    const Vec2 nearest(std::floor(click.x + 0.5), std::floor(click.y + 0.5));
    if (distance(click, nearest) > kPickRadius) return;

    _grid.toggle(static_cast<int>(nearest.x), static_cast<int>(nearest.y));
    _hasEllipse = false;    // the old fit no longer matches the selection
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    GridCanvas::onKeyboard(key, x, y);
    switch (key) {
    case 'g': case 'G':
        _hasEllipse = fitEllipse(_grid.selectedPoints(), _ellipse);
        if (!_hasEllipse) std::cout << "Select at least 5 points that do not lie on a straight line." << std::endl;
        break;
    case 'c': case 'C':
        _grid.clear();
        _hasEllipse = false;
        break;
    default:
        return;
    }
    refresh();
}
