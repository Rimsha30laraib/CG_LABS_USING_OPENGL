#include <iostream>
#include <fstream>
#include <string>
#include <GL/glut.h>

using namespace std;

void myDisplay(void)
{                                        // user defined display function
    glClear(GL_COLOR_BUFFER_BIT);        // clears fb with bg color
    glClearColor(0.9f, 0.9f, 0.9f, 0.0); // set background color
    glColor3f(1, 0, 0);                  // set foreground color

    glBegin(GL_LINE_LOOP);
    glVertex2f(15,50);
    glVertex2f(25,35);
    glVertex2f(30,45);
    glVertex2f(22,45);
    glVertex2f(17,55);
    glVertex2f(27,60);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex2f(55,50);
    glVertex2f(60,55);
    glVertex2f(30,60);
    glEnd();

    glFlush();                           // sends buffer pixels to display screen
}
void Initialize() {
    gluOrtho2D(0.0, 100.0, 0.0, 100.0); // Set up a 2D orthographic viewing region
}
int screenWidth = 640, screenHeight = 480;

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("HT First OGL Program");
    Initialize();
    glutDisplayFunc(myDisplay); // register display func. as callback
    glutMainLoop(); // gui loop that waits for events to occur
    return 0;
}