#include <GL/glut.h>
#include <math.h>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <mmsystem.h>
#include <iostream>
#include <vector>
#include "pixMap.h"

struct Ghost {
    float x, y;
    float speedX, speedY;
};
RGBApixmap bgImage;
// Ghost hunter properties
float hunterX = 0.0f, hunterY = 0.0f;
float hunterSize = 0.1f;  // Initial size of the hunter

// Multiple ghosts
std::vector<Ghost> ghosts;
int numGhosts = 5;  // Number of ghosts
float directionChangeProbability = 0.01f;  
bool gameWon = false; // Flag to check if the game is won

// Function to draw an oval 
void drawOval(float centerX, float centerY, float radiusX, float radiusY) {
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float theta = i * 3.14159f / 180.0f;
        glVertex2f(centerX + radiusX * cos(theta), centerY + radiusY * sin(theta));
    }
    glEnd();
}

// Function to draw a circle 
void drawCircle(float centerX, float centerY, float radius, bool upwards) {
    glBegin(GL_POLYGON);
    for (int i = (upwards ? 0 : 180); i <= (upwards ? 180 : 360); i++) {
        float theta = i * 3.14159f / 180.0f;
        glVertex2f(centerX + radius * cos(theta), centerY + radius * sin(theta));
    }
    glEnd();
}

void drawGhost(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);

    // Draw ghost body
    glColor3f(0.9f, 0.9f, 0.9f);  
    drawCircle(0.0f, 0.2f, 0.1f, true);  
    glBegin(GL_POLYGON);
        glVertex2f(-0.1f, 0.2f);
        glVertex2f(-0.1f, -0.1f);
        glVertex2f(0.1f, -0.1f);
        glVertex2f(0.1f, 0.2f);
    glEnd();
    drawCircle(-0.075f, -0.1f, 0.025f, false);
    drawCircle(-0.025f, -0.1f, 0.025f, false); 
    drawCircle(0.025f, -0.1f, 0.025f, false);  
    drawCircle(0.075f, -0.1f, 0.025f, false);   
    glColor3f(0.0f, 0.0f, 0.0f);  
    drawOval(-0.05f, 0.2f, 0.015f, 0.03f);
    drawOval(0.05f, 0.2f, 0.015f, 0.03f);  
    glPopMatrix();
}

void drawHunter() {
    glPushMatrix();
    glTranslatef(hunterX, hunterY, 0.0f);
    glScalef(hunterSize, hunterSize, 1.0f);  // Scale hunter size based on collisions
    glColor3f(1.0f, 0.0f, 0.0f);  // Red color for the hunter
    drawCircle(0.0f, 0.0f, 0.1f, true);  // Draw a circular hunter
    glPopMatrix();
}

// Update position of all ghosts
void updateGhosts() {
    for (auto& ghost : ghosts) {
        if (static_cast<float>(rand()) / RAND_MAX < directionChangeProbability) {
            ghost.speedX = (static_cast<float>(rand()) / RAND_MAX * 0.02f) - 0.01f;
            ghost.speedY = (static_cast<float>(rand()) / RAND_MAX * 0.02f) - 0.01f;
        }

        ghost.x += ghost.speedX;  
        ghost.y += ghost.speedY;

        // Check for boundary collisions
        if (ghost.x > 1.0f || ghost.x < -1.0f) ghost.speedX = -ghost.speedX;
        if (ghost.y > 1.0f || ghost.y < -1.0f) ghost.speedY = -ghost.speedY;
    }
}

// Check if the hunter is directly above a ghost
bool isHunterAboveGhost(float ghostX, float ghostY) {
    return (hunterX - 0.1f < ghostX && ghostX < hunterX + 0.1f) && (hunterY > ghostY);
}
// Check for collision between ghost and hunter
bool checkCollision(float ghostX, float ghostY) {
    float dx = ghostX - hunterX;
    float dy = ghostY - hunterY;
    float distance = sqrt(dx * dx + dy * dy);
    return distance < 0.15f;  // Adjust the threshold as needed based on sizes
}

void playSound() {
    if (!PlaySound(TEXT("C:\\openglproject\\Ghost_game\\scary.wav"), NULL, SND_ASYNC | SND_FILENAME)) {
        std::cerr << "Failed to play sound. Error code: " << GetLastError() << std::endl;
    }
}
void updateCollisions() {
    for (size_t i = 0; i < ghosts.size(); ) {
        if (checkCollision(ghosts[i].x, ghosts[i].y)) {  // Use the updated collision check
            hunterSize += 0.05f;  // Increase hunter size upon collision
            PlaySound(TEXT("C:\\openglproject\\Ghost_game\\catch.wav"), NULL, SND_ASYNC | SND_FILENAME);
            ghosts.erase(ghosts.begin() + i);  // Remove the ghost from the list
        } else {
            ++i;  // Only increment index if no collision
        }
    }

    // Check if all ghosts are removed
    if (ghosts.empty()) {
        gameWon = true; // Set the flag to true
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glRasterPos2f(-1.0f, -1.0f);
    bgImage.mDraw(); // Draw the background
    for (const auto& ghost : ghosts) {
        drawGhost(ghost.x, ghost.y);  // Draw each ghost
    }

    drawHunter();  // Draw the hunter

    if (gameWon) {
        glColor3f(1.0f, 1.0f, 1.0f);  // White color for the message
        
        // Display "You Win!"
        glRasterPos2f(-0.1f, 0.1f);  // Adjust position as needed
        std::string message = "You Win!";
        for (char c : message) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        }

        // Display the number of ghosts caught
        glRasterPos2f(-0.1f, 0.0f);  // Adjust position for the next line
        std::string message1 = "Ghosts caught: " + std::to_string(numGhosts - ghosts.size());
        for (char c : message1) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        }
    }
   
    glutSwapBuffers();
}

void timer(int) {
    if (!gameWon) {  // Only update if the game is not won
        updateGhosts();
        updateCollisions();
    }
    glutPostRedisplay();  
    glutTimerFunc(16, timer, 0);  
}

void keyboard(int key, int, int) {
    if (gameWon) return;  // Ignore input if the game is won

    if (key == GLUT_KEY_UP) hunterY += 0.05f;
    if (key == GLUT_KEY_DOWN) hunterY -= 0.05f;
    if (key == GLUT_KEY_LEFT) hunterX -= 0.05f;
    if (key == GLUT_KEY_RIGHT) hunterX += 0.05f;
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    if (!bgImage.readBMPFile("C:\\openglproject\\ghost-hard\\bgd.bmp", 1)) {
        std::cerr << "Failed to load background image!" << std::endl;
    }
     playSound();  // Play background sound on initialization
    srand(static_cast<unsigned int>(time(0)));
    for (int i = 0; i < numGhosts; ++i) {
        ghosts.push_back({(static_cast<float>(rand()) / RAND_MAX * 2.0f) - 1.0f,
                          (static_cast<float>(rand()) / RAND_MAX * 2.0f) - 1.0f,
                          (static_cast<float>(rand()) / RAND_MAX * 0.02f) - 0.01f,
                          (static_cast<float>(rand()) / RAND_MAX * 0.02f) - 0.01f});
     } }
   

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OpenGL Ghost Hunter");

    init();  

    glutDisplayFunc(display);  
    glutSpecialFunc(keyboard);  
    glutTimerFunc(0, timer, 0);  

    glutMainLoop();
    return 0;
}
