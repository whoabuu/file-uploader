#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define MAZE_LENGTH 20
#define WALL_SIZE 1.0  // Width of each wall segment
#define WALL_HEIGHT 0.5 // Lower walls

float playerX = 2.0f, playerZ = 0.5f; // Player starts at the entrance
float moveSpeed = 0.1f;

// Simple maze layout (1 = wall, 0 = open path)
int maze[MAZE_LENGTH][4] = {
    {1, 0, 1, 1}, // Start - Open middle path
    {1, 0, 1, 1},
    {1, 0, 0, 1}, // Left turn
    {1, 1, 0, 1},
    {1, 1, 0, 0}, // Right turn
    {1, 1, 1, 0},
    {0, 1, 1, 0}, // Open left
    {0, 1, 0, 1}, // Open right
    {1, 0, 0, 1},
    {1, 0, 1, 1}, // Path continues
    {1, 0, 1, 1},
    {1, 1, 0, 1}, // Right turn
    {1, 1, 0, 0},
    {1, 1, 1, 0},
    {0, 1, 1, 0},
    {0, 1, 0, 1},
    {1, 0, 0, 1},
    {1, 0, 1, 1},
    {1, 0, 1, 1},
    {1, 0, 1, 1} // Exit
};

// Function to check if player is inside a wall
int isWall(float x, float z) {
    int cellX = (int)(x / WALL_SIZE);
    int cellZ = (int)(z / WALL_SIZE);
    
    if (cellZ >= 0 && cellZ < MAZE_LENGTH) {
        if ((cellX == 0 && maze[cellZ][0]) || (cellX == 1 && maze[cellZ][1]) ||
            (cellX == 2 && maze[cellZ][2]) || (cellX == 3 && maze[cellZ][3])) {
            return 1; // Collision with a wall
        }
    }
    return 0;
}

// Function to draw maze walls
void drawWalls() {
    glColor3f(0.5, 0.5, 0.5); // Gray walls
    glBegin(GL_QUADS);

    for (int z = 0; z < MAZE_LENGTH; z++) {
        float zPos = z * WALL_SIZE;
        for (int x = 0; x < 4; x++) {
            if (maze[z][x] == 1) {
                float xPos = x * WALL_SIZE;
                glVertex3f(xPos, 0, zPos);
                glVertex3f(xPos, WALL_HEIGHT, zPos);
                glVertex3f(xPos + WALL_SIZE, WALL_HEIGHT, zPos);
                glVertex3f(xPos + WALL_SIZE, 0, zPos);
            }
        }
    }

    glEnd();
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera setup (facing forward)
    gluLookAt(playerX, 0.5, playerZ,   // Eye position
              playerX, 0.5, playerZ + 1,  // Looking forward
              0.0, 1.0, 0.0);  // Up vector

    // Draw Floor
    glColor3f(0.6, 0.1, 0.1); // Red floor
    glBegin(GL_QUADS);
    glVertex3f(0.0, 0, 0.0);
    glVertex3f(4.0, 0, 0.0);
    glVertex3f(4.0, 0, MAZE_LENGTH * WALL_SIZE);
    glVertex3f(0.0, 0, MAZE_LENGTH * WALL_SIZE);
    glEnd();

    // Draw Walls
    drawWalls();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    float newX = playerX, newZ = playerZ;
    
    switch (key) {
        case 'w': // Move forward (increase Z)
            newZ = playerZ + moveSpeed;
            break;
        case 's': // Move backward (decrease Z)
            newZ = playerZ - moveSpeed;
            break;
        case 'a': // Move left (decrease X)
            newX = playerX - moveSpeed;
            break;
        case 'd': // Move right (increase X)
            newX = playerX + moveSpeed;
            break;
        case 27: // ESC to exit
            exit(0);
    }

    // Check collision before updating position
    if (!isWall(newX, newZ)) {
        playerX = newX;
        playerZ = newZ;
    }

    glutPostRedisplay();
}


// Initialize OpenGL settings
void init() {
    glEnable(GL_DEPTH_TEST);  // Enable depth
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1.33, 0.1, 100);  // Adjusted perspective
    glMatrixMode(GL_MODELVIEW);
}

// Main function
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Simple 3D Maze Game");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMainLoop();

    return 0;
}
