#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <mmsystem.h>
#include <iostream>

float rotationAngle = 0.0f; // Angle for windmill rotation

// Variables for plane animation
float plane_x = 250.0f; // Initial X position of the plane
float plane_y = 230.0f; // Initial Y position of the plane
float plane_speed = -1.0f; // Speed at which the plane moves left and down
bool plane_crashed = false; // Flag to detect crash

// Set crash position here
float crash_position_x = 125.0f; // X position where the plane will crash
float crash_position_y = 40.0f;  // Y position where the plane will crash

// Function Declarations
void display(void);
void drawWind(void);
void drawwindmill(void);
void drawplane();
void drawlandscape();
void Timer(int value);
void keyboard(unsigned char key, int x, int y);
void init(void);
void reshape(GLsizei w, GLsizei h);

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawlandscape();
    drawwindmill();
    drawplane();
    glutSwapBuffers();
}

void playSound(const char* soundFile) {
    if (!PlaySound(TEXT(soundFile), NULL, SND_ASYNC | SND_FILENAME)) {
        std::cerr << "Failed to play sound. Error code: " << GetLastError() << std::endl;
    }
}


void drawWind() { // Single Triangle (Blade)
    glBegin(GL_TRIANGLES);
    glColor3f(0.8, 0.8, 0.8);
    glVertex2f(0.0, 0.0);     // Center of windmill
    glVertex2f(40.0, 10.0);   // Tip of the blade
    glVertex2f(40.0, -10.0);  // Bottom of the blade
    glEnd();
}

void drawwindmill() { // Complete windmill with 4 blades
    // Windmill pole
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.6, 0.0);
    glVertex2f(145.0, 50.0);
    glVertex2f(135.0, 100.0);
    glVertex2f(115.0, 100.0);
    glVertex2f(105.0, 50.0);
    glEnd();

    // Draw 4 blades with rotation
    glPushMatrix();
    glTranslatef(125.0, 100.0, 0.0); // Move to the top of the windmill

    // Rotate each blade
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glRotatef(rotationAngle + i * 90.0f, 0.0, 0.0, 1.0); // Rotate each blade by 90 degrees
        drawWind();
        glPopMatrix();
    }
    glPopMatrix();
}

void Timer(int value) {
    // Update windmill angle for rotation animation
    rotationAngle += 5.0f; // Increase the rotation angle
    if (rotationAngle > 360.0f) rotationAngle -= 360.0f; // Keep it within bounds

    // Animate the plane
    if (!plane_crashed) {
        // Move the plane diagonally downwards at a 45-degree angle
        plane_x += plane_speed; // Move the plane left
        plane_y += plane_speed; // Move the plane down

        // Check if the plane has reached the crash position
        if (plane_x <= crash_position_x && plane_y <= crash_position_y) {
            plane_crashed = true; // Stop moving the plane when it reaches crash position
            playSound("C:\\openglproject\\WindMill\\crash.wav"); // Play crash sound
        }
    }
    glutPostRedisplay();
    glutTimerFunc(30, Timer, 0); // Call Timer again
}
void drawplane() {
    glPushMatrix();
    // Check if the plane has crashed
    if (!plane_crashed) {
        // Draw the moving plane
        glTranslatef(plane_x, plane_y, 0.0); // Translate plane to current position

        // Plane body
        glBegin(GL_TRIANGLES);
            glColor3f(1.0, 1.0, 1.0); // White color for the plane
            glVertex2f(0.0, 0.0);
            glVertex2f(0.0, 10.0);
            glVertex2f(-30.0, 0.0);

            glColor3f(0.2, 0.2, 0.2); // Dark color for the tail
            glVertex2f(-1.0, -2.0);
            glVertex2f(-1.0, 5.0);
            glVertex2f(-17.0, 5.0);
        glEnd();
    } else {
        // If crashed, draw the plane in two parts at the crash site
        glTranslatef(plane_x, plane_y, 0.0); // Use the last position of the plane
        
        // Left part of the plane
        glBegin(GL_TRIANGLES);
           glColor3f(0.2, 0.2, 0.2); // Dark color
            glVertex2f(0.0, 0.0);
            glVertex2f(0.0, 10.0);
            glVertex2f(-15.0, 0.0);
        glEnd();

        // Right part of the plane
        glBegin(GL_TRIANGLES);
             glColor3f(1.0, 1.0, 1.0); // White color 
            glVertex2f(-15.0, 0.0);
            glVertex2f(-15.0, 10.0);
            glVertex2f(-30.0, 0.0);
        glEnd();
    }
    glPopMatrix();
}

void drawlandscape() {
    // Draw a simple landscape (mountains and grass)
    glBegin(GL_QUADS);
    glColor3f(0.0, 1.0, 0.0);
    glVertex2f(250.0, 0.0);
    glVertex2f(250.0, 50.0);
    glVertex2f(0.0, 50.0);
    glVertex2f(0.0, 0.0);
    glEnd();

    /* An attempt at a few snow covered mountains */
   
      glBegin(GL_TRIANGLES);
			glColor3f(0.0, 0.0, 0.6);
			glVertex2f(250.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(200.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(150.0, 50.0);
		   
			//glBegin(GL_TRIANGLES);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(200.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(150.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(100.0, 50.0);
		   
			glColor3f(0.0, 0.0, 0.7);
			glVertex2f(150.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(100.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(50.0, 50.0);
		   
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(100.0, 50.0);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(50.0, 150.0);
			glColor3f(0.0, 0.0, 0.5);
			glVertex2f(0.0, 50.0);
   
      glEnd();
    /* Draw the body of a windmill */
      glBegin(GL_QUADS);
			glColor3f(0.6, 0.6, 0.0);
			glVertex2f(145.0, 50.0);
			glVertex2f(135.0, 100.0);
			glVertex2f(115.0, 100.0);
			glVertex2f(105.0, 50.0);
	  glEnd();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 27) { // ESC key
        exit(0);
    }
}

void init() {
      glClearColor(0.8f, 0.8f, 1.0f, 1.0f);
       
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      gluOrtho2D(0.0, 250.0,0.0, 250.0);
	  
      glMatrixMode(GL_MODELVIEW);
      glLoadIdentity();
}

void reshape(GLsizei w, GLsizei h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 250.0, 0.0, 250.0); // Set up 2D orthographic projection
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(250, 250);
    glutCreateWindow("Plane and Windmill Simulation");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, Timer, 0);
    glutMainLoop();
    return 0;
}
