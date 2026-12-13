#include "MyCanvas.h"

int main(int argc, char** argv)
{
    const int kWindowSize = 600;
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();  // owned by Canvas::_instance
    canvas->create(kWindowSize, kWindowSize, "Best-Fit Ellipse (Extra Credit)");
    glutMainLoop();
    return 0;
}
