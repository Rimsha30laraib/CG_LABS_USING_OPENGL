#include <GL/glut.h>

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Set the viewport
    glViewport(100, 100, 300, 300);
    
    // Set the world window (orthographic projection)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-50.0, 50.0, -50.0, 50.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Draw something simple
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2f(-25.0, -25.0);
    glVertex2f(25.0, -25.0);
    glVertex2f(25.0, 25.0);
    glVertex2f(-25.0, 25.0);
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Viewport and World Window");

    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
