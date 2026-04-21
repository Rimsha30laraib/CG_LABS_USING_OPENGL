#include <GL/glut.h>
#include <vector>
#include <cmath>
#include <iostream>

using namespace std;

// Structure to represent a point
struct Point {
    float x, y;
};

// List of polylines where each polyline is a vector of points
vector<vector<Point>> polylines;
int currentPolyline = -1;
bool dragging = false;
int dragIndex = -1;

// Screen dimensions
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Function to draw a polyline
void drawPolyline(const vector<Point>& polyline) {
    glBegin(GL_LINE_STRIP);
    for (const auto& p : polyline) {
        glVertex2f(p.x, p.y);
    }
    glEnd();
}

// Function to display the scene
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw all polylines
    for (const auto& polyline : polylines) {
        drawPolyline(polyline);
    }

    glutSwapBuffers();
}

// Function to handle mouse input
void mouse(int button, int state, int x, int y) {
    // Convert mouse coordinates
    float mx = (x - WINDOW_WIDTH / 2.0f) / (WINDOW_WIDTH / 2.0f);
    float my = (WINDOW_HEIGHT / 2.0f - y) / (WINDOW_HEIGHT / 2.0f);

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (dragging) {
            // Check if clicking on an existing point
            float minDist = 0.05f;
            for (size_t i = 0; i < polylines[currentPolyline].size(); ++i) {
                float dist = sqrt(pow(polylines[currentPolyline][i].x - mx, 2) +
                    pow(polylines[currentPolyline][i].y - my, 2));
                if (dist < minDist) {
                    dragIndex = i;
                    break;
                }
            }
        }
        else {
            if (currentPolyline == -1) {
                // Start a new polyline
                polylines.push_back(vector<Point>{ {mx, my} });
                currentPolyline = polylines.size() - 1;
            }
            else {
                // Add a point to the current polyline
                polylines[currentPolyline].push_back({ mx, my });
            }
        }
    }

    if (button == GLUT_LEFT_BUTTON && state == GLUT_UP && dragging) {
        dragging = false;
        dragIndex = -1;
    }

    glutPostRedisplay();
}

// Function to handle mouse motion while dragging
void motion(int x, int y) {
    if (dragging && dragIndex != -1 && currentPolyline != -1) {
        // Convert mouse coordinates
        float mx = (x - WINDOW_WIDTH / 2.0f) / (WINDOW_WIDTH / 2.0f);
        float my = (WINDOW_HEIGHT / 2.0f - y) / (WINDOW_HEIGHT / 2.0f);

        // Update the position of the dragged point
        polylines[currentPolyline][dragIndex].x = mx;
        polylines[currentPolyline][dragIndex].y = my;

        glutPostRedisplay();
    }
}

// Function to handle keyboard input
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 'b':
        // Begin a new polyline
        currentPolyline = -1;
        break;
    case 'd':
        if (currentPolyline != -1 && !polylines[currentPolyline].empty()) {
            float minDist = 0.05f;
            size_t deleteIndex = -1;

            // Find the closest point
            float mx = (x - WINDOW_WIDTH / 2.0f) / (WINDOW_WIDTH / 2.0f);
            float my = (WINDOW_HEIGHT / 2.0f - y) / (WINDOW_HEIGHT / 2.0f);
            for (size_t i = 0; i < polylines[currentPolyline].size(); ++i) {
                float dist = sqrt(pow(polylines[currentPolyline][i].x - mx, 2) +
                    pow(polylines[currentPolyline][i].y - my, 2));
                if (dist < minDist) {
                    minDist = dist;
                    deleteIndex = i;
                }
            }

            // Remove the point and reconnect the line
            if (deleteIndex != -1 && polylines[currentPolyline].size() > 1) {
                polylines[currentPolyline].erase(polylines[currentPolyline].begin() + deleteIndex);
            }
        }
        break;
    case 'm':
        // Enable dragging
        dragging = true;
        break;
    case 'q':
        exit(0);
        break;
    default:
        break;
    }
}

// Initialize OpenGL settings
void initGL() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glColor3f(0.0, 0.0, 0.0);
    glLineWidth(2.0);
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Polyline Editor");

    initGL();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
