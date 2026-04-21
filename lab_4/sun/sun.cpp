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

void drawSunWithLines(float cx, float cy, float radius, int rays) {
    // Draw the sun's body (a circle)
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow color
    ngon(100, cx, cy, radius, 0);

    // Draw the sun's rays as lines
     glColor3f(1.0f, 0.8431f, 0.0f); // Golden color for rays
    glBegin(GL_LINES);
    for (int i = 0; i < rays; i++) {
        float angle = 2 * PI * i / rays;
        float x1 = radius * cos(angle) + cx;
        float y1 = radius * sin(angle) + cy;
        float x2 = (radius + 1) * cos(angle) + cx; // Extend ray length
        float y2 = (radius + 1) * sin(angle) + cy;
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    }
    glEnd();
}

void drawSunWithTriangles(float cx, float cy, float radius, int rays) {
    // Draw the sun's body (a circle)
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow color
    ngon(100, cx, cy, radius, 0);

    // Draw the sun's rays as upside-down triangles, closer to the circle
    glColor3f(1.0f, 0.8431f, 0.0f); // Golden color for rays
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < rays; i++) {
        float angle = 2 * PI * i / rays;
        float angleNext = 2 * PI * (i + 1) / rays;

        float x1 = (radius + 0.1) * cos(angle) + cx; // Reduced distance for inner vertex
        float y1 = (radius + 0.1) * sin(angle) + cy;

        float x2 = (radius + 1) * cos(angle + PI / rays) + cx; // Reduced distance for outer vertex (triangle tip)
        float y2 = (radius + 1) * sin(angle + PI / rays) + cy;

        float x3 = (radius + 0.1) * cos(angleNext) + cx; // Reduced distance for inner vertex
        float y3 = (radius + 0.1) * sin(angleNext) + cy;

        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
    }
    glEnd();
}

void display() {
    glClearColor(0.529f, 0.808f, 0.922f, 1.0f); // Sky blue background

    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the first sun with rays as lines
    drawSunWithLines(-5, 0, 3, 20);

    // Draw the second sun with rays as upside-down triangles, closer to the circle
    drawSunWithTriangles(5, 0, 3, 20);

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
    glutCreateWindow("Two Suns");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
