#include "Canvas.h"
#include <cmath>

std::unique_ptr<Canvas> Canvas::_instance;

namespace
{
    const int kCurveSegments = 180;
    const GLfloat kPointSize = 8.0f;

    void DisplayCallback() { Canvas::GetInstance().display(); }
    void ReshapeCallback(int w, int h) { Canvas::GetInstance().reshape(w, h); }
    void MouseCallback(int button, int state, int x, int y) { Canvas::GetInstance().onMouseButton(button, state, x, y); }
    void MotionCallback(int x, int y) { Canvas::GetInstance().onMouseMotion(x, y); }
    void KeyboardCallback(unsigned char key, int x, int y) { Canvas::GetInstance().onKeyboard(key, x, y); }
}

Canvas::Canvas() : _width(0), _height(0) {}
Canvas::~Canvas() {}
void Canvas::onMouseMotion(int, int) {}
void Canvas::clear() { glClear(GL_COLOR_BUFFER_BIT); }
void Canvas::swapBuffers() { glutSwapBuffers(); }
void Canvas::refresh() { glutPostRedisplay(); }

void Canvas::drawPoint(const Vec2& position, const Color& color)
{
    glColor3ub(color.red, color.green, color.blue);
    glBegin(GL_POINTS);
    glVertex2d(position.x, _height - position.y);
    glEnd();
}

void Canvas::drawCircle(const Vec2& center, double radius, const Color& color, GLfloat lineWidth)
{
    drawEllipse(center, radius, radius, 0.0, color, lineWidth);
}

void Canvas::drawEllipse(const Vec2& center, double radiusX, double radiusY, double angle,
                         const Color& color, GLfloat lineWidth)
{
    const double step = 2.0 * std::acos(-1.0) / kCurveSegments;
    const double c = std::cos(angle), s = std::sin(angle);
    glColor3ub(color.red, color.green, color.blue);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < kCurveSegments; ++i) {
        const double u = radiusX * std::cos(i * step), v = radiusY * std::sin(i * step);
        glVertex2d(center.x + u * c - v * s, _height - (center.y + u * s + v * c));
    }
    glEnd();
}

void Canvas::reshape(GLuint width, GLuint height)
{
    _width = width;
    _height = height;
    glViewport(0, 0, _width, _height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, _width, 0, _height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

Canvas& Canvas::GetInstance() { return *_instance; }
void Canvas::SetInstance(Canvas* instance) { _instance.reset(instance); }

void Canvas::create(GLuint width, GLuint height, const std::string& title)
{
    _width = width;
    _height = height;
    glutInitWindowSize(_width, _height);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutCreateWindow(title.c_str());
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(kPointSize);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(DisplayCallback);
    glutReshapeFunc(ReshapeCallback);
    glutKeyboardFunc(KeyboardCallback);
    glutMouseFunc(MouseCallback);
    glutMotionFunc(MotionCallback);
    Canvas::SetInstance(this);
}
