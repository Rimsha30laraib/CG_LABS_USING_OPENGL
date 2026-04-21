#include <gl/glut.h>
#include <iostream>
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "pixMap.h"

using namespace std;

int screenWidth = 640;
int screenHeight = 480;
int score;
RGBApixmap bgImage;

class Point2
{
public:
    Point2() : x(0.0f), y(0.0f) {}
    Point2(float xx, float yy) : x(xx), y(yy) {}
    void set(float xx, float yy) { x = xx; y = yy; }
    float getX() const { return x; }
    float getY() const { return y; }
    void draw() const
    {
        glPointSize(2.0);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
        glEnable(GL_POINT_SMOOTH);
        glBegin(GL_POINTS);
        glVertex2f((GLfloat)x, (GLfloat)y);
        glEnd();
        glDisable(GL_POINT_SMOOTH);
    }

private:
    float x, y;
};

class Spider
{
private:
    enum State
    {
        ALIVE,
        DEAD
    } state;
    RGBApixmap pix[2];

public:
    float pos_X, pos_Y;
    bool isMoving;
    float spiderSpeed;
    float moveSpeed = 2.0f;
    float moveDirectionX = 1.0f;
    float moveDirectionY = 0.5f;
    float moveChangeInterval = 2.0f; // Time in seconds to change direction
    float moveChangeTimer = 0.0f; // Timer to track change interval

    Spider() {}

    Spider(Point2 pos) : pos_X(pos.getX()), pos_Y(pos.getY()), isMoving(true), spiderSpeed(400.0f)
    {
        string fname[2] = {"C:\\openglproject\\spider_shooting_game\\spider.bmp", "C:\\openglproject\\spider_shooting_game\\mak3.bmp"}; // Replace with actual image filenames
        for (int i = 0; i < 2; i++)
        {
            pix[i].readBMPFile(fname[i], 1);
            pix[i].setChromaKey(255, 255, 255);
        }
        // Initialize random movement
        moveDirectionX = (rand() % 3 - 1) * moveSpeed;
        moveDirectionY = (rand() % 3 - 1) * moveSpeed;
    }

    void setState(int i)
    {
        state = (i == 1) ? DEAD : ALIVE;
    }

    int getState() const
    {
        return (state == DEAD) ? 1 : 0;
    }

    void changePosition(float dx, float dy)
    {
        pos_X += dx;
        pos_Y += dy;
    }

    void die();
    void render();
    void updateRandomPosition();
};

void Spider::die()
{
    if (state != DEAD) // Ensure die is called only once
    {
        isMoving = false; // Stop movement
        state = DEAD; // Change state to DEAD
    }
}

void Spider::updateRandomPosition()
{
    if (isMoving && state != DEAD) // Prevent movement if dead
    {
        moveChangeTimer += 1.0f / 60.0f; // Assume 60 FPS for simplicity

        if (moveChangeTimer >= moveChangeInterval)
        {
            moveDirectionX = (rand() % 3 - 1) * moveSpeed;
            moveDirectionY = (rand() % 3 - 1) * moveSpeed;
            moveChangeTimer = 0.0f;
        }

        pos_X += moveDirectionX;
        pos_Y += moveDirectionY;

        // Boundary checks
        if (pos_X <= 0 || pos_X >= screenWidth - 64) // Assuming spider's width is 64
        {
            moveDirectionX *= -1;
        }
        if (pos_Y <= 0 || pos_Y >= screenHeight - 64) // Assuming spider's height is 64
        {
            moveDirectionY *= -1;
        }
    }
}

void Spider::render() {
    glEnable(GL_BLEND); // Enable blending
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Set blend function

    glRasterPos2f(pos_X, pos_Y);

    if (state == DEAD) {
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f); // Opaque color for dead spider
        pix[1].mDraw(); // Draw spider sprite when dead
    } else if (isMoving) {
        glColor4f(1.0f, 1.0f, 1.0f, 0.5f); // White color with 50% transparency
        pix[0].mDraw(); // Draw spider sprite when moving
    }

    glDisable(GL_BLEND); // Disable blending after rendering
}
