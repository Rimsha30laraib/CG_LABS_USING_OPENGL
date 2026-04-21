#include <iostream>
#include <fstream>
#include <string>
#include <GL/glut.h>

using namespace std;

int screenWidth = 640, screenHeight = 480;

void bitmap_output(int x, int y, string s, void* font) {
    int len, i;
    glRasterPos2f(x, y);
    len = s.length();
    for (i = 0; i < len; i++) {
        glutBitmapCharacter(font, s[i]);
    }
}

void myDisplay(void) {
    glClear(GL_COLOR_BUFFER_BIT); // Clears framebuffer with background color
    
    glColor3f(1, 0, 0); // Set foreground color
    bitmap_output(40, 230, "This is written in GLUT bitmap font", GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(1, 0, 0); // Set foreground color
    bitmap_output(30, 210, "More bitmap in a fixed 9 by 15 font", GLUT_BITMAP_9_BY_15);

    glColor3f(0, 1, 0); // Set a different foreground color
    bitmap_output(70, 35, "Helvetica is yet another bitmap font", GLUT_BITMAP_HELVETICA_18);

    glFlush(); // Sends buffer pixels to display screen
}

void myInit() {
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f); // Set background color
    glColor3f(1.0, 0.0, 0.0); // Set drawing color

    glMatrixMode(GL_PROJECTION); // Select the Projection matrix
    glLoadIdentity(); // Reset the matrix
    gluOrtho2D(0.0, screenWidth, 0.0, screenHeight); // Set the coordinate system
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("Experiment with Images");

    myInit();
    glutDisplayFunc(myDisplay); // Register display func. as callback
    glutMainLoop(); // Enter the event-processing loop

    return 0;
}
