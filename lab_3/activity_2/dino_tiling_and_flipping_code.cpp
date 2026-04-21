#include <GL/glut.h>
#include <fstream>
#include <iostream>

using namespace std;

void drawPolyLineFile(char *fileName) {
    fstream inStream;
    inStream.open(fileName, ios::in); // open the file
    if (inStream.fail())
        return;
    
    GLint numpolys, numLines, x, y;
    inStream >> numpolys;
    // read the number of polylines
    for (int j = 0; j < numpolys; j++) { // read each polyline
        inStream >> numLines;
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i < numLines; i++) {
            inStream >> x >> y; // read the next x, y pair
            glVertex2i(x, y);
        }
        glEnd();
    }
    inStream.close();
}

void setWindow(double left, double right, double bottom, double top) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(left, right, bottom, top);
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen
    
    // Tiling with flipping
    for (int i = 0; i < 14; i++) {
        for (int j = 0; j < 14; j++) {
            if ((i + j) % 2 == 0) {
                setWindow(0.0, 640.0, 0.0, 480.0);  // Normal orientation
            } else {
                setWindow(0.0, 640.0, 480.0, 0.0);  // Flipped vertically
            }
            
            glViewport(i * 64, j * 44, 64, 44);
            drawPolyLineFile("dino");
        }
    }

    glFlush(); // Ensure all OpenGL commands are executed
}

void init(void) {
    glClearColor(1.0, 1.0, 1.0, 1.0); // Set background color to white
    glColor3f(0.0, 0.0, 0.0);         // Set drawing color to black
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 640.0, 0.0, 480.0); // Set the coordinate system
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);   // Set the window size
    glutInitWindowPosition(100, 150); // Position the window
    glutCreateWindow("Dinosaur Tiling and Flipping Drawing"); // Create the window with a title
    glutDisplayFunc(display);  // Register the display callback function
    init();                    // Initialize the OpenGL environment
    glutMainLoop();            // Enter the event-processing loop
    return 0;
}
