#include <GL/glut.h>
#include <cmath>
#include <ctime>
#include <iostream>

using namespace std;

float deg = 0.0f; // Add a global degree variable for rotation

void tooth0(){
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.2, 0.2);
    glVertex2f(0.6, 0.2);
    glVertex2f(0.6, 0.8);
    glVertex2f(0.0, 1.0);
    glEnd();
}

void tooth1(double r) {
    double rad = 6.0 * 3.1416 / 180.0; // Convert degrees to radians
    double sin6 = r * sin(rad); // Fix sin and cos calculations
    double cos6 = r * cos(rad);
    
    glPushMatrix();
    glTranslatef(cos6, -sin6, 0.0);
    glScalef(2.2 * sin6, 2.0 * sin6, 1.0); // Scale the tooth
    tooth0();
    glPopMatrix();
}

void gear(double r) {
    glPushMatrix();
    for (int i = 0; i <= 30; ++i) {  // Fix the loop condition
        tooth1(r);
        glRotatef(12.0, 0.0, 0.0, 1.0); // Rotate to position each tooth
    }
    glPopMatrix();
}

void move() {
    float speed = 0.01; // Adjust the speed
    static int oldTime = clock(), newTime;
    
    newTime = clock();
    deg += (newTime - oldTime) * speed; // Update degree for rotation
    oldTime = newTime;

    glutPostRedisplay(); // Request a redraw
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen
    glPushMatrix();
    
    glTranslatef(320.0, 240.0, 0.0); // Move the gear to the center of the screen
    glRotatef(deg, 0.0, 0.0, 1.0);  // Apply rotation based on `deg`
    gear(100.0); // Increase the radius of the gear (e.g., 100.0 instead of 1.0)
    
    glPopMatrix();
    glFlush(); // Ensure all OpenGL commands are executed
}


void init(void) {
    glClearColor(0.0,0.0,0.0,0.0); // Set background color to black
    glColor3f(0.0f, 1.0f, 0.0f)   ;    // Set drawing color to green
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 640.0, 0.0, 480.0); // Set the coordinate system
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);     // Set the window size
    glutInitWindowPosition(100, 150); // Position the window
    glutCreateWindow("Gear Wheel");   // Create the window with a title
    glutDisplayFunc(display);         // Register the display callback function
    glutIdleFunc(move);               // Register the idle callback to continuously update the display
    init();                           // Initialize the OpenGL environment
    glutMainLoop();                   // Enter the event-processing loop
    return 0;
}
