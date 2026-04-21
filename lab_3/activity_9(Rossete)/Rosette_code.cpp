#include <GL/glut.h>
#include <cmath>

const float PI = 3.14159265f;

struct Point2 {
    float x, y;
};

void Rosette(int N, float radius) {
    if (N < 3) return; // Ensure there are enough points to form a rosette

    // Create an array to hold the vertices
    Point2* pt = new Point2[N];

    // Calculate the vertices
    double angleInc = 2 * PI / N;
    for (int i = 0; i < N; i++) {
        double angle = i * angleInc;
        pt[i].x = radius * cos(angle);
        pt[i].y = radius * sin(angle);
    }

    // Draw lines connecting each pair of vertices
    glBegin(GL_LINES);
    for (int i = 0; i < N - 1; i++) {
        for (int j = i + 1; j < N; j++) {
            glVertex2f(pt[i].x, pt[i].y);
            glVertex2f(pt[j].x, pt[j].y);
        }
    }
    glEnd();

    // Clean up
    delete[] pt;
}

void display() {
    glClearColor(0.0314f, 0.0392f, 0.3216f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the first rosette with 16 points at position (-10, 0)
    glColor3f(0.9294f, 0.1294f, 0.5333f); // Set color
    glPushMatrix(); // Save current matrix
    glTranslatef(-10.0f, 0.0f, 0.0f); // Move to position (-10, 0)
    Rosette(16, 5.0f);
    glPopMatrix(); // Restore previous matrix

    // Draw the second rosette with 11 points at position (0, 0)
    glColor3f(0.1f, 0.9f, 0.1f); // Set a different color
    glPushMatrix(); // Save current matrix
    // No translation needed, already at (0, 0)
    Rosette(11, 5.0f);
    glPopMatrix(); // Restore previous matrix

    // Draw the third rosette with 5 points at position (10, 0)
    glColor3f(0.1f, 0.1f, 0.9f); // Set a different color
    glPushMatrix(); // Save current matrix
    glTranslatef(10.0f, 0.0f, 0.0f); // Move to position (10, 0)
    Rosette(5, 5.0f);
    glPopMatrix(); // Restore previous matrix

    glFlush();
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-20.0, 20.0, -10.0, 10.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Lab Activity (6): Circle using Polygon");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
