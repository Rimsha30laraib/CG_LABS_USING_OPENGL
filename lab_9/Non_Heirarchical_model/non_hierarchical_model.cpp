#include <GL/glut.h>
#include <cmath>
#include <stdio.h>
using namespace std;

const float PI = 3.14159265f;

// Global variable to store car position
float carPosX = 0.0f; // Initial car position
bool carMoving = false; // Flag to check if the car is moving

// Function to draw a filled or outlined circle
void drawCircle(int n, float cx, float cy, float radius, float rotAngle, bool fill = true) {
    if (n < 3) return; // Ensure a valid number of sides
    glBegin(fill ? GL_POLYGON : GL_LINE_LOOP);
    double angle = rotAngle * PI / 180; // Initial angle
    double angleInc = 2 * PI / n;       // Angle increment
    for (int k = 0; k < n; k++) {
        glVertex2f(radius * cos(angle) + cx, radius * sin(angle) + cy);
        angle += angleInc;
    }
    glEnd();
}



// Function to draw the road
void drawRoad() {
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f); // Dark gray color for the road
    glVertex2f(0.0f, 0.0f);      // Bottom-left corner
    glVertex2f(640.0f, 0.0f);    // Bottom-right corner
    glVertex2f(640.0f, 50.0f);   // Top-right corner
    glVertex2f(0.0f, 50.0f);      // Top-left corner
    glEnd();
}

// Function to draw the sun
void drawSun(float centerX, float centerY, float radius) {
    glColor3f(1.0f, 1.0f, 0.0f); // Set color to yellow
    drawCircle(30, centerX, centerY, radius, 0.0f); // Draw sun
}

// Function to draw buildings
void drawBuilding(float x, float height) {
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f); // Set building color to gray
    glVertex2f(x, 50);            // Bottom-left
    glVertex2f(x + 80, 50);       // Bottom-right
    glVertex2f(x + 80, height);  // Top-right
    glVertex2f(x, height);       // Top-left
    glEnd();
}

void drawhalfCircle(float centerX, float centerY, float radius, bool upwards) {
    glBegin(GL_POLYGON);
    for (int i = (upwards ? 0 : 180); i <= (upwards ? 180 : 360); i++) {
        float theta = i * PI / 180.0f;
        glVertex2f(centerX + radius * cos(theta), centerY + radius * sin(theta));
    }
    glEnd();
}
// Function to draw a cloud
void drawCloud(float centerX, float centerY) {
    glColor3f(1.0f, 1.0f, 1.0f); // Set color to white
    drawCircle(20, centerX - 20, centerY, 20, 0.0f); // Left part of cloud
    drawCircle(20, centerX + 20, centerY, 20, 0.0f); // Right part of cloud
    drawCircle(20, centerX, centerY + 10, 20, 0.0f); // Center part of cloud
}
//Function to draw a line
void drawLine(float x1, float y1, float x2, float y2) {
   glColor3f(1.0f, 1.0f, 1.0f); // white color
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    // Draw the sky (background)
    glColor3f(0.53f, 0.81f, 0.92f); // Sky blue color
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 480.0f);  // Top-left
        glVertex2f(640.0f, 480.0f); // Top-right
        glVertex2f(640.0f, 0.0f);   // Bottom-right
        glVertex2f(0.0f, 0.0f);     // Bottom-left
    glEnd();

    // Draw the road
    drawRoad();

    // Draw buildings
    drawBuilding(30, 180); // First building
    drawBuilding(140, 250); // Second building
    drawBuilding(250, 280); // Third building
    drawBuilding(360, 200); // First building
    drawBuilding(470, 300); // Second building

    // Draw the sun
    drawSun(550.0f, 400.0f, 30.0f); // Sun at position (550, 400) with radius 30
    
     // Draw clouds
    drawCloud(150.0f, 400.0f); // First cloud
    drawCloud(300.0f, 420.0f); // Second cloud
    drawCloud(450.0f, 380.0f); // Third cloud

    // Draw the car body
   glColor3f(1.0f, 0.0f, 0.0f); // Set color to pure red

    glBegin(GL_QUADS);
        glVertex2f(carPosX, 50.0f);          // Adjusted Y position for the car body
        glVertex2f(carPosX + 50.0f, 50.0f);
        glVertex2f(carPosX + 50.0f, 75.0f); // Adjusted height
        glVertex2f(carPosX, 75.0f);          // Adjusted height
    glEnd();

    // Draw the half-circle above the car body
    glColor3f(0.0, 0.0, 0.0); // Set drawing color to black
    drawhalfCircle(carPosX + 25.0f, 75.0f, 10.0f, true); // Half-circle above the car body

    // Draw the wheels
    glColor3f(0.0f, 0.0f, 0.0f); // Black color for the wheels
    float wheelRadius = 10.0f;
    float wheelOffsetX = 10.0f; // Offset for wheels from the left edge of the car
    float wheelY = 40.0f; // Adjusted position of the wheels

    // Draw left wheel
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(carPosX + wheelOffsetX, wheelY); // Center of the wheel
        for (int i = 0; i <= 360; i += 10) {
            float angle = i * 3.14159f / 180.0f; // Convert to radians
            glVertex2f(carPosX + wheelOffsetX + cos(angle) * wheelRadius,
                       wheelY + sin(angle) * wheelRadius);
        }
    glEnd();

    // Draw right wheel
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(carPosX + wheelOffsetX + 30.0f, wheelY); // Center of the wheel
        for (int i = 0; i <= 360; i += 10) {
            float angle = i * 3.14159f / 180.0f; // Convert to radians
            glVertex2f(carPosX + wheelOffsetX + 30.0f + cos(angle) * wheelRadius,
                       wheelY + sin(angle) * wheelRadius);
        }
    glEnd();

 // Draw the red line in between the car and the road
    drawLine(0, 25.0,700, 25.0f); // Vertical line in the middle of the car

    glFlush(); // Render now
}

// Timer function to update car position
void update(int value) {
    if (carMoving) {
        // Move the car right by 5 units, check boundary
        if (carPosX < 580.0f) { // Prevent crossing right border
            carPosX += 5.0f;
        } else {
            carMoving = false; // Stop moving if it reaches the right border
        }
        glutPostRedisplay(); // Request a redraw
    }
    glutTimerFunc(50, update, 0); // Call this function again after 50 milliseconds
}


// Menu callback function
void menu(int option) {
    switch (option) {
        case 1:
            carMoving = true; // Set the flag to true to start moving
            update(0); // Start the update timer
            glutPostRedisplay();
            break;
        case 2:
            // Reset car position
            carPosX = 0.0f; // Reset position to center
            carMoving = false; // Stop moving
            glutPostRedisplay();
            break;
        case 3:
            exit(0); // Exit the application
            break;
    }
}

// Function to create the menu
void createMenu() {
    int submenu = glutCreateMenu(menu);
    glutAddMenuEntry("Start Car", 1);
    glutAddMenuEntry("Reset Car", 2);
    glutAddMenuEntry("Exit", 3);
    glutAttachMenu(GLUT_RIGHT_BUTTON); // Attach menu to right mouse button
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Car Animation");
    // glClearColor(1.0f, 1.0f, 1.0f); // Set background color to white
    gluOrtho2D(0.0f, 640.0f, 0.0f, 480.0f); // Set the coordinate system
    glutDisplayFunc(display);
    createMenu(); // Create the menu
    // glutKeyboardFunc(keyboard); // Register keyboard callback
    glutMainLoop();
    return 0;
}



