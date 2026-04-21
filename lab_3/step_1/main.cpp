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
void myMouse(int button,int state,int mx,int my){
    if(button==GLUT_LEFT_BUTTON&&state==GLUT_DOWN){
        glutPostRedisplay();
    }
    if(button==GLUT_RIGHT_BUTTON&&state==GLUT_DOWN){
        glClear(GL_COLOR_BUFFER_BIT);
        glFlush();
    }
}
void myInit(){
    glClearColor(0.9f,0.9f,0.9f,0.0);
    glColor3f(3,0,0);
}
void myReshape(int w,int h){
    screenHeight=h;
    screenWidth=w;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0,(GLdouble)screenWidth,0.0,(GLdouble)screenHeight);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

}
void mouseMove(int x,int y){
    glutPostRedisplay();

}
void myKeys(unsigned char key, int x, int y) {
    switch (key) {
        case 'q': // Exit the program when 'q' is pressed
            exit(0);
            break;
        case 's':
            // Add any action you want to trigger when 's' is pressed
            break;
    }      
    glutPostRedisplay(); // Redraw the scene after handling the key press
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("Experiment with Images");
    myInit();
    glutReshapeFunc(myReshape);
    glutDisplayFunc(myDisplay); // register display func. as callback
    glutMouseFunc(myMouse);
    glutKeyboardFunc(myKeys);
    glutMotionFunc(mouseMove);
    glutMainLoop(); // gui loop that waits for events to occur
    return 0;
}
