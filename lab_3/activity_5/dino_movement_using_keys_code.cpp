#include <GL/glut.h>
#include <fstream>
#include <iostream>

using namespace std;

double viewportXmin = 0.0, viewportXmax = 640.0, viewportYmin = 0.0, viewportYmax = 480.0;
int ReferenceX = 0, ReferenceY = 0;

void drawPolyLineFile(char *fileName) {
    fstream inStream;
    inStream.open(fileName, ios::in); // open the file
    if (inStream.fail())
        return;
    glClear(GL_COLOR_BUFFER_BIT); // clear the screen
    GLint numpolys, numLines, x, y;
    inStream >> numpolys;
    // read the number of polylines
    for (int j = 0; j < numpolys; j++) // read each polyline
    {
        inStream >> numLines;
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i < numLines; i++) {
            inStream >> x >> y; // read the next x, y pair
            glVertex2i(x, y);
        }
        glEnd();
    }
    glFlush();
    inStream.close();
}

void display(void) {
    drawPolyLineFile("dino"); // Assuming dino.dat contains the dinosaur's coordinates
}

void init(void) {
    glClearColor(1.0, 1.0, 1.0, 1.0); // Set background color to white
    glColor3f(0.0, 0.0, 0.0);         // Set drawing color to black
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(viewportXmin, viewportXmax, viewportYmin, viewportYmax); // Set the coordinate system
}

void SetViewport() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(viewportXmin, viewportXmax, viewportYmin, viewportYmax); // Update the coordinate system
}

void myMouse(int button, int state, int x, int y) {
    // Remember the location of the mouse when the button was pressed
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        ReferenceX = x;
        ReferenceY = y;
    }
}

void myMotion(int x, int y) {
    // Translate the viewport according to the distance from the reference
    int dx = x - ReferenceX;
    int dy = -(y - ReferenceY); // because the y-axis is down
    viewportXmin += dx;
    viewportXmax += dx;
    viewportYmin += dy;
    viewportYmax += dy;
    SetViewport();

    ReferenceX = x;
    ReferenceY = y;

    glutPostRedisplay(); // Puts a "redraw" event in the event queue
}

void myKey(unsigned char key, int x, int y) {
    switch (key) {
        case 'u': // Move the viewport up
            viewportYmin -= 2;
            viewportYmax -= 2;
            SetViewport();
            break;
        case 'd': // Move the viewport down
            viewportYmin += 2;
            viewportYmax += 2;
            SetViewport();
            break;
        case 'l': // Move the viewport left
            viewportXmin -= 2;
            viewportXmax -= 2;
            SetViewport();
            break;
        case 'r': // Move the viewport right
            viewportXmin += 2;
            viewportXmax += 2;
            SetViewport();
            break;
    }
    glutPostRedisplay(); // Puts a "redraw" event in the event queue
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);   // Set the window size
    glutInitWindowPosition(100, 150); // Position the window
    glutCreateWindow("Dinosaur movement using Keyboard and Mouse"); // Create the window with a title
    glutDisplayFunc(display);  // Register the display callback function
    glutMouseFunc(myMouse);    // Register mouse callback function
    glutMotionFunc(myMotion);  // Register mouse motion callback function
    glutKeyboardFunc(myKey);   // Register keyboard callback function
    init();                    // Initialize the OpenGL environment
    glutMainLoop();            // Enter the event-processing loop
    return 0;
}
