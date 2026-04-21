#pragma once
#include <windows.h> // For PlaySound
#include <mmsystem.h> // For PlaySound
#include <GL/glut.h> // Include OpenGL header
#include "pixMap.h" // Include the header where RGBApixmap is defined
#pragma comment(lib, "winmm.lib") // Link with winmm.lib
RGBApixmap bgImage;
class Point2
{
public:
    Point2() : x(0.0f), y(0.0f) {} // constructor 1
    Point2(float xx, float yy) : x(xx), y(yy) {} // constructor 2
    void set(float xx, float yy) { x = xx; y = yy; }
    float getX() { return x; }
    float getY() { return y; }
    void draw(void)
    {
        glPointSize(2.0);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
        glEnable(GL_POINT_SMOOTH);

        glBegin(GL_POINTS); // draw this point
            glVertex2f((GLfloat)x, (GLfloat)y);
        glEnd();

        glDisable(GL_POINT_SMOOTH);
    } // end draw
private:
    float x, y;
}; // end class Point2

class Mario
{
public:
// Existing variables...
    bool isJumping; // To track if Mario is currently jumping
    float jumpSpeed; // Speed of the jump
    float gravity; // Gravity to bring Mario back down

    RGBApixmap pix[5]; // Array for storing different sprites
    enum State { STANDING, RUNNING1, RUNNING2, RUNNING3, JUMPING, DIE } state;
    enum ModeType { STAY, RUN, R, JUMP, DEAD } mode;
    enum DirectionType { LEFT, RIGHT } direction; // enum to track direction
    float pos_X, pos_Y;
    float speed; // Speed of Mario's movement
    float windowWidth, windowHeight;  // Store window dimensions

    Mario(Point2 pos, float moveSpeed = 1.0f ,float winWidth = 800, float winHeight = 600)
        : windowWidth(winWidth), windowHeight(winHeight)
    {
        pos_X = pos.getX();
        pos_Y = pos.getY();
        state = STANDING;
        mode = STAY;
        speed = moveSpeed;
        isJumping=false; 
        jumpSpeed=70.0f; 
        gravity=0.2f;
        loadSprites(); // Load the sprites when Mario is created
    }
  void jump()
{
    if (!isJumping) {
        isJumping = true;
        jumpSpeed = 70.0f;  // Higher initial jump speed for a faster ascent
        
       // Play the jump sound
         if (!PlaySound(TEXT("C:\\openglproject\\Mario_Game\\jump.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT)) {
        std::cerr << "Failed to play sound. Error: " << GetLastError() << std::endl;
    } else {
        std::cout << "Sound played successfully." << std::endl;
    }
    }
}


  void update()
{
    if (isJumping) {
        pos_Y += jumpSpeed;  // Move Mario upwards
        jumpSpeed -= gravity;  // Apply gravity

        // Prevent Mario from jumping above the top boundary (360)
        if (pos_Y + 32.0f > 390.0f) {  // Assuming 32.0f is Mario's height
            pos_Y = 390.0f - 32.0f;  // Stop at the top boundary
            jumpSpeed = 0;
        }

        // Ensure Mario doesn't fall below the ground (0)
        if (pos_Y <= 0.0f) {
            pos_Y = 0.0f;
            isJumping = false;  // Stop jumping
            jumpSpeed = 70.0f;  // Reset jump speed for the next jump
        }
    }
}
void changePosition(float dx, float dy)
{
    // Calculate the new position
    float newX = pos_X + dx;
    float newY = pos_Y + dy;

    // Ensure Mario stays within horizontal boundaries (0 and 588)
    if (newX < 0) {
        pos_X = 0.0f;  // Stop at the left boundary
        // std::cout << "Reached left boundary. Stopping Mario at X: " << pos_X << std::endl;
    } else if (newX + 32.0f > 588.0f) {  // Assuming Mario's width is 32.0f
        pos_X = 588.0f - 32.0f;  // Stop at the right boundary
        // std::cout << "Reached right boundary. Stopping Mario at X: " << pos_X << std::endl;
    } else {
        pos_X = newX;  // Allow normal movement within the boundary
    }

    // Ensure Mario stays within vertical boundaries (0 and 360)
    if (newY < 0) {
        pos_Y = 0.0f;  // Stop at the bottom boundary
        // std::cout << "Reached bottom boundary. Stopping Mario at Y: " << pos_Y << std::endl;
    } else if (newY + 32.0f > 360.0f) {  // Assuming Mario's height is 32.0f
        pos_Y = 360.0f - 32.0f;  // Stop at the top boundary
        // std::cout << "Reached top boundary. Stopping Mario at Y: " << pos_Y << std::endl;
    } else {
        pos_Y = newY;  // Allow normal movement within the boundary
    }

    // std::cout << "Mario's position updated to: (" << pos_X << ", " << pos_Y << ")" << std::endl;
}

    void setPosition(float x, float y)
    {
        pos_X = x;
        pos_Y = y;
    }
void render()
{   
    glEnable(GL_BLEND); // Enable blending
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Set the blend function

    // Determine which sprite to use based on Mario's state
    int spriteIndex = 0;
    switch (state)
    {
        case STANDING: spriteIndex = 0; break;
        case RUNNING1: spriteIndex = 1; break;
        case RUNNING2: spriteIndex = 2; break;
        case RUNNING3: spriteIndex = 3; break;
        case JUMPING: spriteIndex = 4; break;
        case DIE: spriteIndex = 4; break;
    }

    // Render the sprite if the index is valid
    if (spriteIndex >= 0 && spriteIndex < 5)
    {
        glPushMatrix();
        glTranslatef(pos_X, pos_Y, 0.0f); // Move to Mario's position
        pix[spriteIndex].mDraw(); // Draw the sprite
        glPopMatrix();
    }

    glDisable(GL_BLEND); // Disable blending after rendering
}

    void changeMode(ModeType m)
    {
        mode = m;
        switch (mode)
        {
        case STAY:
            state = STANDING;
            break;
        case RUN:
            state = RUNNING1;
            break;
        case R:
            state = RUNNING2;
            break;
        case JUMP:
            state = JUMPING;
            break;
        case DEAD:
            state = DIE;
            break;
        }
    }
void run()
{   
    update(); // Handle jumping updates

    if (mode == RUN) {
        // Cycle through running states
        switch (state)
        {
        case RUNNING1:
            state = RUNNING2; 
            break;
        case RUNNING2:
            state = RUNNING3;
            break;
        case RUNNING3:
            state = RUNNING1;
            break;
        }

        // Check the direction and move accordingly
        float dx = (direction == RIGHT) ? speed : -speed;

        // Use changePosition to move Mario, ensuring boundaries are respected
        changePosition(dx, 0);
    }

    glRasterPos2i(this->pos_X, this->pos_Y);
    pix[state].mDraw();
}
    void die()
    {
        state = DIE;
    }

    // void changePosition(float dx, float dy)
    // {
    //     pos_X += dx;
    //     pos_Y += dy;
    //     std::cout << "Position updated to: (" << pos_X << ", " << pos_Y << ")" << std::endl;
    // }

private:
    void loadSprites()
    {
        // Load your sprite images into the pix array
        pix[0].readBMPFile("MarioStanding.bmp", 1.0f);
        pix[1].readBMPFile("MarioRun1.bmp", 1.0f);
        pix[2].readBMPFile("MarioRun2.bmp", 1.0f);
        pix[3].readBMPFile("MarioRun3.bmp", 1.0f);
        pix[4].readBMPFile("MarioJump.bmp", 1.0f);

        // Optionally set a chroma key if needed
        for (int i = 0; i < 5; ++i)
        {
            pix[i].setChromaKey(192, 192, 192); // Assuming green is the chroma key color
        }
    }
};
