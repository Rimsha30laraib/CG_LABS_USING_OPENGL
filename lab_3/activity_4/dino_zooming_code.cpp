#include <GL/glut.h>
#include <fstream>
#include <iostream>

using namespace std;

// Renamed variables to avoid conflicts with std::left and std::right
double viewLeft = 0.0, viewRight = 640.0, viewBottom = 0.0, viewTop = 480.0;

void drawPolyLineFile(char *fileName){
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
    glFlush();
    inStream.close();
} 

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT); // clear the screen
    drawPolyLineFile("dino"); // Assuming dino.dat contains the dinosaur's coordinates
}

void Keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case '-': // Zoom in
            viewLeft += 10.0;
            viewRight -= 10.0;
            viewBottom += 7.5;
            viewTop -= 7.5;
            break;

        case '+': // Zoom out
            viewLeft -= 10.0;
            viewRight += 10.0;
            viewBottom -= 7.5;
            viewTop += 7.5;
            break;

        case 'q': exit(0); // Quit the application
    }

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(viewLeft, viewRight, viewBottom, viewTop); // Update the coordinate system based on zoom
    glutPostRedisplay();
}

void init(void)
{
    glClearColor(1.0, 1.0, 1.0, 1.0); // Set background color to white
    glColor3f(0.0, 0.0, 0.0);         // Set drawing color to black
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(viewLeft, viewRight, viewBottom, viewTop); // Set the coordinate system
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);   // Set the window size
    glutInitWindowPosition(100, 150); // Position the window
    glutCreateWindow("Dinosaur Zooming "); // Create the window with a title
    glutDisplayFunc(display);  // Register the display callback function
    glutKeyboardFunc(Keyboard); // Register the keyboard input callback function
    init();                    // Initialize the OpenGL environment
    glutMainLoop();            // Enter the event-processing loop
    return 0;
}
