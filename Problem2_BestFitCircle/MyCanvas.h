#ifndef MyCanvas_h
#define MyCanvas_h

#include "GridCanvas.h"
#include "CircleFitter.h"

//! Problem 2: click toggles a point, G fits a circle, C clears.
class MyCanvas : public GridCanvas
{
public:
    MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    bool _hasCircle;        //!< True while a fitted circle is on screen.
    Circle _circle;         //!< Grid units.
};

#endif // MyCanvas_h
