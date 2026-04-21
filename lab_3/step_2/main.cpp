#include <iostream>
#include <fstream>
#include <string>
#include <GL/glut.h>

using namespace std;


int screenWidth = 640, screenHeight = 480;
void myDisplay(void)
{                                        // user defined display function
    glClear(GL_COLOR_BUFFER_BIT);        // clears fb with bg color
    // glClearColor(0.9f, 0.9f, 0.9f, 0.0); // set background color
    // glColor3f(1, 0, 0);                  // set foreground color
    glFlush();                           // sends buffer pixels to display screen
}
void drawDot(int xx, int yy) {
    // glPointSize(5.0);
    glBegin(GL_POINTS);
    // glColor3f(1.0, 0.0, 0.0);
    glVertex2i(xx, yy);
    glEnd();
}
void myMouse(int button,int state,int x,int y){
    if(button==GLUT_LEFT_BUTTON&&state==GLUT_DOWN)
        drawDot(x,screenHeight-y);
        // glutPostRedisplay();
    
    if(button==GLUT_RIGHT_BUTTON&&state==GLUT_DOWN)
        glClear(GL_COLOR_BUFFER_BIT);
        // glFlush();
    // }
    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("Experiment with Images");
    glutDisplayFunc(myDisplay); // register display func. as callback
    glutMouseFunc(myMouse);
    glutMainLoop(); // gui loop that waits for events to occur
    return 0;
}
