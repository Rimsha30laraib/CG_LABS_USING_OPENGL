#include <GL/glut.h>
#include <windows.h>
// #include "wav.h"

float color[3] = {1.0, 0.0, 0.0};  // Initial color is red

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3fv(color);
    glBegin(GL_POLYGON);
    glVertex2f(-0.5, -0.5);
    glVertex2f(0.5, -0.5);
    glVertex2f(0.5, 0.5);
    glVertex2f(-0.5, 0.5);
    glEnd();

    glFlush();
}

void keyboard(unsigned char key, int x, int y) {
    switch(key){
        case 'r':
        color[0] = 1.0; color[1] = 0.0; color[2] = 0.0;  // Red
        break;

        case 'g':
        color[0] = 0.0; color[1] = 1.0; color[2] = 0.0;  // Green
        break;

        case 'b':
        color[0] = 0.0; color[1] = 0.0; color[2] = 1.0;  // Blue
        break;

        case 'p':
        PlayForegroundSound("ouch.wav");
        break;

    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Keyboard Interaction");

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
