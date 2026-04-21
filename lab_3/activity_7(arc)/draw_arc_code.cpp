#include <GL/glut.h>
#include <cmath>

// Structure to represent a point
struct Point2 {
    float x, y;
    Point2(float x, float y) : x(x), y(y) {}
};

// Function to draw an arc
void drawArc(Point2 center, float radius, float startAngle, float sweep) {
    // startAngle and sweep are in degrees
    const int n = 30; // number of intermediate segments in arc
    float angle = startAngle * M_PI / 180.0f; // initial angle in radians
    float angleInc = sweep * M_PI / (180.0f * n); // angle increment
    float cx = center.x, cy = center.y;

    glBegin(GL_LINE_STRIP); // Begin drawing the arc
    for (int k = 0; k <= n; k++, angle += angleInc) {
        glVertex2f(cx + radius * cos(angle), cy + radius * sin(angle));
    }
    glEnd(); // End drawing the arc
}

// Display function
void display() {
    // Clear the screen with a white background
    glClear(GL_COLOR_BUFFER_BIT);

    // Set arc color to red
    glColor3f(1.0, 0.0, 0.0);
    // Draw a quarter-circle arc centered at (0, 0) with a radius of 50
    drawArc(Point2(0.0f, 0.0f), 50.0f, 0.0f, 90.0f); // Start at 0 degrees, end at 90 degrees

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
    glutCreateWindow("Draw Arc");  // Create the window with a title

    // Call the initialization function
    init();

    // Register the display callback function
    glutDisplayFunc(display);

    // Enter the GLUT main loop
    glutMainLoop();
    return 0;
}
