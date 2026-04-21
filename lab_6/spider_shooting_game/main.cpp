#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <GL/glut.h>
#include "pixMap.h"
#include "Spider.h"
#include <mmsystem.h> // For PlaySound

using namespace std;

Spider spider(Point2(320, 240)); // Initialize Spider at the center of the window

float bulletX = 300; 
float bulletY = 20;  
const float bulletSpeed = 5.0f; 
float bulletDX = 0.0f; 
float bulletDY = 0.0f; 

const float leftBoundary = 0.0f;
const float rightBoundary = 640.0f;
const float bottomBoundary = 0.0f;
const float topBoundary = 480.0f;

bool hasPlayedSound = false;
// RGBApixmap bgImage; // Declare the background image

void myInit(void) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(leftBoundary, rightBoundary, bottomBoundary, topBoundary);
    glMatrixMode(GL_MODELVIEW);
    
    // Load background image
    if (!bgImage.readBMPFile("C:\\openglproject\\spider_shooting_game\\bgd.bmp", 1)) {
        std::cerr << "Failed to load background image!" << std::endl;
    }

    // Seed the random number generator
    srand(static_cast<unsigned int>(time(nullptr)));
}

void drawBullet(float x, float y, float width, float height) {
    glColor3f(1.0f, 0.0f, 0.0f); // Red color for the bullet

    // Draw rectangle for bullet base
    glBegin(GL_QUADS);
    glVertex2f(x - width / 2, y - height / 2); // Bottom-left
    glVertex2f(x + width / 2, y - height / 2); // Bottom-right
    glVertex2f(x + width / 2, y + height / 2); // Top-right
    glVertex2f(x - width / 2, y + height / 2); // Top-left
    glEnd();

    // Draw upward-pointing triangle (bullet) above the rectangle
    glBegin(GL_TRIANGLES);
    glVertex2f(x, y + height / 2 + height / 4); // Top center of the triangle (tip pointing up)
    glVertex2f(x - width / 2, y + height / 2); // Bottom left
    glVertex2f(x + width / 2, y + height / 2); // Bottom right
    glEnd();
}

void updateBulletPosition() {
    bulletX += bulletDX;
    bulletY += bulletDY;

    // Boundary checks
    if (bulletX < leftBoundary) bulletX = leftBoundary;
    if (bulletX > rightBoundary) bulletX = rightBoundary;
    if (bulletY < bottomBoundary) bulletY = bottomBoundary;
    if (bulletY > topBoundary) bulletY = topBoundary;

    if (bulletDY <= 0.0f) {
        hasPlayedSound = false;
    }
}

void fireBullet(float dx, float dy) {
    bulletDX = dx;
    bulletDY = dy;
}

bool checkCollision(float bulletX, float bulletY, float spiderX, float spiderY, float spiderWidth, float spiderHeight) {
    float bulletWidth = 20.0f;
    float bulletHeight = 30.0f;

    // Calculate the bullet's tip position
    float bulletTipX = bulletX;
    float bulletTipY = bulletY + bulletHeight;

    // Define the spider's center coordinates
    float spiderCenterX = spiderX + spiderWidth / 2;
    float spiderCenterY = spiderY + spiderHeight / 2;

    // Define a smaller hitbox area around the center of the spider
    float hitBoxWidth = spiderWidth / 6;  // Reduced hitbox to 1/6th of the spider's width
    float hitBoxHeight = spiderHeight / 6;  // Reduced hitbox to 1/6th of the spider's height

    // Check if the bullet's tip is within the smaller hitbox area
    return (bulletTipX > (spiderCenterX - hitBoxWidth / 2) && bulletTipX < (spiderCenterX + hitBoxWidth / 2) &&
            bulletTipY > (spiderCenterY - hitBoxHeight / 2) && bulletTipY < (spiderCenterY + hitBoxHeight / 2));
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw background image
    glRasterPos2f(0, 0);
    bgImage.mDraw();

    spider.render();
    drawBullet(bulletX, bulletY, 20, 30); // Draw the bullet at its current position

    glutSwapBuffers();
}

void myKB_Handler(unsigned char key, int mx, int my) {
    switch (key) {
    case 'q':
        exit(0);
        break;
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:
            fireBullet(0.0f, bulletSpeed);  // Move bullet upward
            break;
        case GLUT_KEY_DOWN:
            fireBullet(0.0f, -bulletSpeed); // Move bullet downward
            break;
        case GLUT_KEY_LEFT:
            fireBullet(-bulletSpeed, 0.0f); // Move bullet left
            break;
        case GLUT_KEY_RIGHT:
            fireBullet(bulletSpeed, 0.0f);  // Move bullet right
            break;
    }
    glutPostRedisplay();
}

void timer(int value) {
    spider.updateRandomPosition();
    updateBulletPosition();

    if (checkCollision(bulletX, bulletY, spider.pos_X, spider.pos_Y, 64, 64)) {
        // Change the spider's sprite first
        

        if (!hasPlayedSound) {
            PlaySound(TEXT("C:\\openglproject\\spider_shooting_game\\shoot.wav"), NULL, SND_ASYNC); // Play sound on collision
            hasPlayedSound = true;
        }
spider.die();  // Change spider sprite
        // Move the bullet off-screen after collision
        bulletX = -100; // Move bullet off-screen
        bulletY = -100; // Move bullet off-screen
    }

    glutPostRedisplay();
    glutTimerFunc(1000 / 60, timer, 0); // Update at 60 FPS
}


void specialKeysUp(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP:
    case GLUT_KEY_DOWN:
        bulletDY = 0.0f; // Stop vertical movement
        break;
    case GLUT_KEY_LEFT:
    case GLUT_KEY_RIGHT:
        bulletDX = 0.0f; // Stop horizontal movement
        break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutCreateWindow("Spider Game");

    myInit(); // Initialize OpenGL settings

    glutDisplayFunc(display);
    glutKeyboardFunc(myKB_Handler);
    glutSpecialFunc(specialKeys);
    glutSpecialUpFunc(specialKeysUp);
    glutTimerFunc(0, timer, 0); // Set up the timer (60 FPS)

    glutMainLoop();
    return 0;
}
