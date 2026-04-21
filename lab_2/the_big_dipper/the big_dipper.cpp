#include <iostream>
#include <fstream>
#include <string>
#include <GL/glut.h>

using namespace std;

void myDisplay(void) {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer
    glClearColor(1.0, 1.0, 1.0, 1.0); // Set the background color to white

    glColor3f(0.0, 0.0, 0.0); // Set the dot color to black

    glPointSize(5.0); // Set the size of the points
    glBegin(GL_POINTS);

    // Define the positions of the stars in the Big Dipper (using given coordinates)
    glVertex2i(289, 190); // Dubhe
    glVertex2i(320, 128); // Merak
    glVertex2i(239, 67);  // Phecda
    glVertex2i(194, 101); // Megrez
    glVertex2i(129, 83);  // Alioth
    glVertex2i(75, 73);   // Mizar
    glVertex2i(74, 74);   // Alcor
    glVertex2i(20, 10);   // Alkaid

    glEnd();
    glFlush();                           // sends buffer pixels to display screen
}
void init(void) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 340.0, 0.0, 200.0); // Set up an orthographic projection with a suitable range
}
int screenWidth = 640, screenHeight = 480;

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("HT First OGL Program");
    init();
    glutDisplayFunc(myDisplay); // register display func. as callback
    glutMainLoop(); // gui loop that waits for events to occur
    return 0;
}