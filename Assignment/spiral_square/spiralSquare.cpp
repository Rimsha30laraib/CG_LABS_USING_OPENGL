#include <GL/glut.h>  // Include the GLUT library
#include <cmath>      // Include cmath for trigonometric functions

float x = 0.0f, y = 0.0f;  // Starting position of the "turtle"
float angle = 0.0f;        // Starting angle (facing right initially)

// Convert degrees to radians
float toRadians(float degrees) {
    return degrees * (M_PI / 180.0f);  // Convert degrees to radians for angle calculations
}

// Move forward in the current direction
void forward(float distance) {
    x += distance * cos(toRadians(angle));  // Update x position based on angle and distance
    y += distance * sin(toRadians(angle));  // Update y position based on angle and distance
    glVertex2f(x, y);  // Plot the point at the new (x, y) coordinates
}

// Turn right by a specific angle
void right(float turnAngle) {
    angle -= turnAngle;  // Decrease the angle for a right turn
}

// Turn left by a specific angle
void left(float turnAngle) {
    angle += turnAngle;  // Increase the angle for a left turn
}

// Draw a spiral using "forward" and "right" commands
void drawSpiral(float initialSize, float increment, int turns) {
    glBegin(GL_LINE_STRIP);  // Begin drawing a line strip for the spiral

    glColor3f(0.0f, 0.0f, 1.0f);  // Set color to blue for the spiral

    float size = initialSize;  // Start with the initial size
    for (int i = 0; i < turns; ++i) {  // Loop for a specified number of turns
        forward(size);  // Move forward by the current size
        right(10);      // Turn right by 10 degrees to create the spiral effect
        size += increment;  // Increase the size for the next step
    }

    glEnd();  // End drawing the spiral
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the display
    glLoadIdentity();              // Reset transformations

    x = 0.0f;  // Reset position to the center
    y = 0.0f;  // Reset y position
    angle = 0.0f;  // Reset angle to initial direction (facing right)

    drawSpiral(0.1f, 0.05f, 200);  // Draw spiral with specific size, increment, and number of turns

    glFlush();  // Flush the buffer to display the spiral
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);                          // Initialize GLUT
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);    // Set single buffering and RGB color mode
    glutInitWindowSize(500, 500);                   // Set window size to 500x500 pixels
    glutCreateWindow("OpenGL Spiral Drawing");      // Create a window with title

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);           // Set background to black
    glMatrixMode(GL_PROJECTION);                    // Set up projection matrix
    glLoadIdentity();                               // Reset projection matrix
    gluOrtho2D(-1, 1, -1, 1);                       // Set coordinate system

    glutDisplayFunc(display);                       // Register display callback function
    glutMainLoop();                                 // Enter the main event loop
    return 0;                                       // End of program
}
