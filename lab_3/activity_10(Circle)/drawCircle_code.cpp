#include <GL/glut.h>
#include <cmath>

// Function to draw a circle
void drawCircle(float centerX, float centerY, float radius) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float theta = i * (M_PI / 180);  // Convert degree to radians
        float x = centerX + radius * cos(theta);
        float y = centerY + radius * sin(theta);
        glVertex2f(x, y);
    }
    glEnd();
}

// Display function
void display() {
    // Clear the screen with a white background
    glClear(GL_COLOR_BUFFER_BIT);

    // Set circle color to blue
    glColor3f(0.0, 0.0, 1.0);
    // Draw a circle at the origin with a radius of 50
    drawCircle(0.0, 0.0, 50.0);

    // Flush the drawing to the screen
    glFlush();
}

// Initialization function
void init() {
    // Set the background color to white
    glClearColor(1.0, 1.0, 1.0, 1.0);

    // Set up the projection (orthographic projection in this case)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-100.0, 100.0, -100.0, 100.0);  // Set the visible area

    // Switch to model view matrix
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);  // Set the window size
    glutCreateWindow("Draw Circle");  // Create the window with a title

    // Call the initialization function
    init();

    // Register the display callback function
    glutDisplayFunc(display);

    // Enter the GLUT main loop
    glutMainLoop();
    return 0;
}
