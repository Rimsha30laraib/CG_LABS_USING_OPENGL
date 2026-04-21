#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <GL/glut.h>
#include "pixMap.h"
#include "Mario.h"

// Global Mario object
Mario mario(Point2(0,0)); // Initialize Mario at the center of the window

void myInit(void)
{
    glClearColor(0.75f, 0.75f, 0.75f, 1.0f); // Set background color to light grey
     glEnable(GL_BLEND); // Enable blending
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Set blend function


    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 640, 0, 480);
    glMatrixMode(GL_MODELVIEW);
    // Correct usage of PlaySound
    PlaySound(TEXT("C:\\openglproject\\Mario_Game\\jump.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    glLoadIdentity();
     // Load background image
    if (!bgImage.readBMPFile("C:\\openglproject\\Mario_Game\\bgd.bmp", 1)) {
        std::cerr << "Failed to load background image!" << std::endl;
    }
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glRasterPos2f(0, 0);
    bgImage.mDraw(); // Draw the background
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // Update Mario
    mario.run(); // Ensure this is called to update Mario's position

    // Render Mario
    mario.render();
      // Disable blending after rendering
    glDisable(GL_BLEND);

    glutSwapBuffers(); // Swap the front and back buffers
}

void timer(int value) {
    // Call display function to update animation
    glutPostRedisplay();
    // Set the timer to call itself after a certain time
    glutTimerFunc(76, timer, 0); // roughly 60 FPS
}

void myKB_Handler(unsigned char key, int mx, int my)
{
    switch (key)
    {
    case 'r':
        // Example action, change Mario's mode or state
        mario.changeMode(Mario::RUN);
        break;

    case 'q':
        // Example action to quit the application
        exit(0);
        break;
    }

    glutPostRedisplay();
}

void pressKeySpecial(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT:
        mario.changeMode(Mario::RUN);
        mario.direction = Mario::LEFT;
        break;
    case GLUT_KEY_RIGHT:
        mario.changeMode(Mario::RUN);
        mario.direction = Mario::RIGHT;
        break;
    case GLUT_KEY_UP:
        mario.jump(); // Initiate the jump
        mario.changeMode(Mario::JUMP);
        break;
    case GLUT_KEY_DOWN:
        mario.changeMode(Mario::STAY);
        break;
    }

    glutPostRedisplay();
}

void releaseKeySpecial(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_LEFT:
    case GLUT_KEY_RIGHT:
        mario.changeMode(Mario::STAY); // Stop running when the key is released
        break;

    case GLUT_KEY_UP:
        mario.changeMode(Mario::STAY);
        break;

    case GLUT_KEY_DOWN:
        mario.changeMode(Mario::STAY);
        break;
    }

    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH); // Use double buffering
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(10, 10);
    glutCreateWindow("MY Mario");

    // Register callback functions
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutSpecialFunc(pressKeySpecial);
    glutSpecialUpFunc(releaseKeySpecial);
    glutKeyboardFunc(myKB_Handler);

    myInit(); // Initialize OpenGL settings

    // Enter the GLUT event processing loop
    glutMainLoop();
}