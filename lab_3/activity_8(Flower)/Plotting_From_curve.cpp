#include <GL/glut.h>
#include <cmath>

const int NUMPOINTS = 200; // the number of sample points to use for the parametric function

#define CIRCLE 1
#define ROSE 4

float xmin, xmax, ymin, ymax;
float tmin = 0.0, tmax = 2 * M_PI; // Range of t
float xArray[NUMPOINTS], yArray[NUMPOINTS]; // Arrays to store points on the curve

// Parametric equations for (x(t), y(t))
float x(float t) {
    // Example: Rose curve with 4 petals
    return cos(4 * t) * cos(t); 
}

float y(float t) {
    // Example: Rose curve with 4 petals
    return cos(4 * t) * sin(t); 
}

void computeCurve() {
    float dt = (tmax - tmin) / (NUMPOINTS - 1); // Increment in t

    for (int i = 0; i < NUMPOINTS; i++) {
        float t = tmin + i * dt;
        xArray[i] = x(t);
        yArray[i] = y(t);
    }
}

void plotCurve() {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < NUMPOINTS; i++) {
        glVertex2f(xArray[i], yArray[i]);
    }
    glEnd();
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    // Set color for drawing
    glColor3f(1.0f, 0.75f, 0.8f);  // Pink color

    glLineWidth(5.0f);

    // Calculate and store points on curve in an array
    computeCurve();

    // Determine the window limits (xmin, xmax, ymin, ymax) based on the curve
    xmin = xmax = xArray[0];
    ymin = ymax = yArray[0];
    for (int i = 1; i < NUMPOINTS; i++) {
        if (xArray[i] < xmin) xmin = xArray[i];
        if (xArray[i] > xmax) xmax = xArray[i];
        if (yArray[i] < ymin) ymin = yArray[i];
        if (yArray[i] > ymax) ymax = yArray[i];
    }

    // Set the window
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(xmin, xmax, ymin, ymax);

    // Plot curve using lineTo and moveTo (glVertex2f in OpenGL)
    plotCurve();

    glFlush(); // Force drawing to the screen
}

void setBackgroundColor(float r, float g, float b) {
    glClearColor(r, g, b, 1.0);
}

void clearScreen() {
    glClear(GL_COLOR_BUFFER_BIT);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Parametric Curve");
    glutDisplayFunc(display);
    setBackgroundColor(1, 1, 1); // White background
    glutMainLoop();
    return 0;
}
