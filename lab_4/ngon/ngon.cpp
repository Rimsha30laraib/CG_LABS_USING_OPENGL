#include <GL/glut.h>
#include <cmath>

const float PI = 3.14159265f;

void ngon(int n, float cx, float cy, float radius, float rotAngle) {
    if (n < 3) return; // Bad number of sides

    glBegin(GL_POLYGON); // Begin drawing the polygon
    double angle = rotAngle * PI / 180; // Initial angle
    double angleInc = 2 * PI / n;       // Angle increment

    for (int k = 0; k < n; k++) {       // Repeat n times
        glVertex2f(radius * cos(angle) + cx, radius * sin(angle) + cy);
        angle += angleInc;
    }

    glEnd(); // End drawing the polygon
}

void display() {
    glClearColor(0.0314f, 0.0392f, 0.3216f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.9294f, 0.1294f, 0.5333f);
    // Draw a hexagon centered at (6,3) with radius 2
    ngon(19, 6, 3, 2, 0);

    glColor3f(0.9294f, 0.1294f, 0.5333f);
    // Draw a hexagon centered at (0,3) with radius 2
    ngon(6, 0, 3, 2, 0);

    glColor3f(0.9294f, 0.1294f, 0.5333f);
    // Draw a hexagon centered at (-6,3) with radius 2
    ngon(10, -6, 3, 2, 0);


    glFlush();
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-10.0, 10.0, -10.0, 10.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Polygons");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
