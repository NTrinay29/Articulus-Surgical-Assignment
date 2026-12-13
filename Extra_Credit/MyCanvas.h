#ifndef MyCanvas_h
#define MyCanvas_h

#include "GridCanvas.h"
#include "EllipseFitter.h"

//! Extra credit: like Problem 2, but G fits an ellipse instead of a circle.
class MyCanvas : public GridCanvas
{
public:
    MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    bool _hasEllipse;       //!< True while a fitted ellipse is on screen.
    Ellipse _ellipse;       //!< Grid units.
};

#endif // MyCanvas_h
