#include <iostream>
#include <GL/glut.h>

using namespace std;

void myDisplay(void) {
    glClear(GL_COLOR_BUFFER_BIT);         // Clears framebuffer with background color
    glClearColor(0.9f, 0.9f, 0.9f, 0.0);  // Set background color

    glColor3f(0.5, 0.5, 0.5); // Grey color
    glBegin(GL_LINES);
    glVertex2i(25, 50);
    glVertex2i(25, 30);
    glVertex2i(50, 50);
    glVertex2i(50, 30);
    glVertex2i(25, 30);
    glVertex2i(50, 30);
   
    //for door
    glVertex2i(30, 30);
    glVertex2i(30, 40);
    glVertex2i(35, 30);
    glVertex2i(35, 40);
    glVertex2i(30, 40);
    glVertex2i(35, 40);

    //for window
    glVertex2i(42, 40);
    glVertex2i(42, 45);
    glVertex2i(45, 40);
    glVertex2i(45, 45);
    glVertex2i(42, 40);
    glVertex2i(45, 40);
    glVertex2i(42, 45);
    glVertex2i(45, 45);

//for roof
    glVertex2i(50,50);
    glVertex2i( 38,62);

    glVertex2i( 38,62);
    glVertex2i( 32,57);

    //for chimmeny
    glVertex2i( 32,57);
    glVertex2i( 32,62);
    glVertex2i( 30,55);
    glVertex2i( 30,62);
    glVertex2i( 32,62);
    glVertex2i( 30,62);
    //for roof
    glVertex2i( 25,50);
    glVertex2i( 30,55);

    glEnd();

    glFlush(); // Sends buffer pixels to display screen
}

void Initialize() {
    gluOrtho2D(0.0, 100.0, 0.0, 100.0); // Set up a 2D orthographic viewing region
}

int screenWidth = 640, screenHeight = 480;

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("MY First 2D Picture");

    Initialize(); // Initialize the projection matrix
    glutDisplayFunc(myDisplay); // Register display function as callback
    glutMainLoop(); // GUI loop that waits for events to occur
    return 0;
}
