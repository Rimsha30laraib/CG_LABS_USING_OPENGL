#include <GL/glut.h>
#include <cmath>

void flakeMotif() {
    // Increase the coordinates for a larger motif
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(10.0f, 0.0f);  // Larger y-coordinate
    glVertex2f(12.0f, 10.0f);  // Larger x and y
    glVertex2f(14.0f, 10.0f);
    glVertex2f(12.0f, 0.0f);  // Larger x and y
    glVertex2f(16.0f, 0.0f);
    glVertex2f(18.0f, 10.0f);
    glVertex2f(20.0f, 10.0f);  // Larger x and y
    glVertex2f(18.0f, 0.0f);
    glVertex2f(25.0f, 0.0f);  // Larger x and y
    glVertex2f(27.0f, -1.0f);
    glEnd();
}

void drawFlake() {
    for (int count = 0; count < 6; count++) {
        // Draw the motif
        flakeMotif();

        // Flip the motif vertically (reflection around x-axis)
        glPushMatrix();
        glTranslatef(0.0f, -2.0f, 0.0f); 
        glScalef(1.0, -1.0, 1.0);
        flakeMotif();
        glPopMatrix();

        // Rotate by 60 degrees to position for the next spoke
        glRotatef(60.0, 0.0, 0.0, 1.0);
    }
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

    glPushMatrix();
    glTranslatef(320.0f, 240.0f, 0.0f); // Move the drawing to the center of the window
    
    // Apply scaling to enlarge the snowflake
    glScalef(5.0, 5.0, 1.0);  // Scale by 5x in both x and y directions
    drawFlake(); // Draw the snowflake

    glPopMatrix();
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
    glutCreateWindow("Snowflake Drawing"); // Create the window with a title
    glutDisplayFunc(display);  // Register the display callback function
    init();                    // Initialize the OpenGL environment
    glutMainLoop();            // Enter the event-processing loop
    return 0;
}
