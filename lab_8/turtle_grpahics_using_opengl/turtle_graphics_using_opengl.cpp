#include <GL/glut.h>
#include <cmath>
#include <iostream>

// Define the turtle's state
float turtleX = 0.0f;  // Turtle's current X position
float turtleY = 0.0f;  // Turtle's current Y position
float turtleAngle = 0.0f;  // Turtle's current direction (angle in degrees)

const float DEG_TO_RAD = 3.14159f / 180.0f;  // Conversion factor for degrees to radians

// Function to move the turtle forward
void turtleForward(float distance) {
    // Calculate new position based on current angle and distance
    float newX = turtleX + distance * cos(turtleAngle * DEG_TO_RAD);
    float newY = turtleY + distance * sin(turtleAngle * DEG_TO_RAD);

    // Draw a line from current position to new position
    glBegin(GL_LINES);
        glVertex2f(turtleX, turtleY);  // Start of line (current position)
        glVertex2f(newX, newY);        // End of line (new position)
    glEnd();

    // Update turtle's position
    turtleX = newX;
    turtleY = newY;

    glFlush();  // Ensure drawing happens immediately
}

// Function to turn the turtle left (counterclockwise)
void turtleTurnLeft(float angle) {
    turtleAngle += angle;  // Increase angle
}

// Function to turn the turtle right (clockwise)
void turtleTurnRight(float angle) {
    turtleAngle -= angle;  // Decrease angle
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the screen
    
    // Example turtle drawing
    turtleForward(0.5f);    // Move forward 0.5 units
    turtleTurnLeft(90.0f);  // Turn left by 90 degrees
    turtleForward(0.5f);    // Move forward again
    turtleTurnLeft(90.0f);  // Turn left by 90 degrees
    turtleForward(0.5f);    // Move forward again to create a square
    turtleTurnLeft(90.0f);
    turtleForward(0.5f);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutCreateWindow("Turtle Graphics with OpenGL");
    glClearColor(1.0, 1.0, 1.0, 1.0);  // Set background color to white
    glColor3f(0.0, 0.0, 0.0);          // Set drawing color to black
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
