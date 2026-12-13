#ifndef Canvas_h
#define Canvas_h

#include <cstdlib>
#include <string>
#include <memory>
#include "glut.h"
#include "Geometry.h"

//! RGB color with 0-255 components.
struct Color
{
    GLubyte red, green, blue;
};

//! 2D window (starter framework, extended). Origin is the upper left corner, Y points down.
class Canvas
{
public:
    virtual ~Canvas();
    void create(GLuint width, GLuint height, const std::string& title);
    void reshape(GLuint width, GLuint height);
    virtual void display() = 0;
    virtual void onKeyboard(unsigned char key, int x, int y) = 0;
    virtual void onMouseButton(int button, int state, int x, int y) = 0;
    //! Mouse movement while a button is held (added for click-and-drag).
    virtual void onMouseMotion(int x, int y);
    static Canvas& GetInstance();

protected:
    Canvas();
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    void refresh();
    void clear();
    void swapBuffers();
    void drawPoint(const Vec2& position, const Color& color);
    void drawCircle(const Vec2& center, double radius, const Color& color, GLfloat lineWidth);
    //! angle: rotation of the radiusX axis in radians, from +X towards +Y.
    void drawEllipse(const Vec2& center, double radiusX, double radiusY, double angle,
                     const Color& color, GLfloat lineWidth);
    static void SetInstance(Canvas* instance);

    GLuint _width;
    GLuint _height;
    static std::unique_ptr<Canvas> _instance;
};

#endif // Canvas_h
