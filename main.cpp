
#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <stdio.h>
#include <gl/gl.h>
#include <gl/glut.h>

// ---------- Constants ----------
const int COLS = 16;
const int ROWS = 17;
const int NUM_CARS = 24;
const float CAR_W = 1.0f;
const float CAR_H = 0.65f;
const int START_X = 7;

// ---------- Global Variables ----------
int playerX = START_X;
int playerY = 0;
float carX[NUM_CARS];
int carY[NUM_CARS];
int score = 0;

// ---------- Function Prototypes ----------
void InitGraphics(int argc, char* argv[]);
void SetTransformations();
void OnDisplay();
void DrawRect(float x, float y, float w, float h);
void DrawRoad();
void DrawCars();
void InitCars();
void MoveCars();
void OnSpecialKeyPress(int key, int x, int y);
void CheckCollision();
void CheckWin();
void ShowScore();

// ---------- Main ----------
int main(int argc, char* argv[]) {
    InitCars();
    InitGraphics(argc, argv);
    return 0;
}

// ---------- Window Setup ----------
void InitGraphics(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(640, 680);
    glutCreateWindow("Road Crossing - Score: 0");
    glutDisplayFunc(OnDisplay);
    glutIdleFunc(OnDisplay);
    glutSpecialFunc(OnSpecialKeyPress);
    SetTransformations();
    glutMainLoop();
}

// ---------- Transformations ----------
void SetTransformations() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, COLS, 0, ROWS);
    glMatrixMode(GL_MODELVIEW);
}

// ---------- Drawing Functions ----------
void DrawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

// ---------- Draw Road ----------
void DrawRoad() {
    // Safe zones
    glColor3f(0.42, 0.75, 0.35);
    DrawRect(0, 0, COLS, 1);
    DrawRect(0, 4, COLS, 1);
    DrawRect(0, 8, COLS, 1);
    DrawRect(0, 12, COLS, 1);
    DrawRect(0, 16, COLS, 1);
    // Traffic lanes
    glColor3f(0.35, 0.36, 0.38);
    DrawRect(0, 1, COLS, 3);
    DrawRect(0, 5, COLS, 3);
    DrawRect(0, 9, COLS, 3);
    DrawRect(0, 13, COLS, 3);
}

// ---------- Draw Cars ----------
void DrawCars() {
    glColor3f(0.89, 0.29, 0.29);
    for (int i = 0; i < NUM_CARS; i++) {
        float carYPosition = carY[i] + (1.0f - CAR_H) / 2.0f;
        DrawRect(carX[i], carYPosition, CAR_W, CAR_H);
    }
}

// ---------- Initialize Cars ----------
void InitCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Assign two cars to each traffic row
        int lane = i / 2;
        // Calculate the correct traffic row
        carY[i] = 1 + (lane / 3) * 4 + (lane % 3);
        // Place the two cars at different horizontal positions
        carX[i] = ((i % 2) * 8 + (lane * 3)) % COLS;
    }
}

// ---------- Move Cars ----------
void MoveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Odd rows move right, even rows move left
        int dir = (carY[i] % 2 == 1) ? 1 : -1;
        carX[i] += dir * 0.05f;
        // Move car back to the other side when it leaves the screen
        if (dir == 1 && carX[i] >= COLS) {
            carX[i] = -CAR_W;
        }
        if (dir == -1 && carX[i] <= -CAR_W) {
            carX[i] = COLS;
        }
    }
}

// ---------- Check Collision ----------
void CheckCollision() {
    for (int i = 0; i < NUM_CARS; i++) {
        if (carY[i] == playerY &&
            playerX < carX[i] + CAR_W &&
            playerX + 1 > carX[i]) {
            // Reset score and player position
            score = 0;
            playerX = START_X;
            playerY = 0;
            ShowScore();
            return;
        }
    }
}

// ---------- Check Win ----------
void CheckWin() {
    if (playerY == 16) {
        score++;
        ShowScore();
        playerX = START_X;
        playerY = 0;
    }
}

// ---------- Update Window Title ----------
void ShowScore() {
    char title[50];
    sprintf(title, "Road Crossing - Score: %d", score);
    glutSetWindowTitle(title);
}

// ---------- Display ----------
void OnDisplay() {
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    DrawRoad();
    DrawCars();
    // Draw player
    glColor3f(1, 0.83, 0);
    DrawRect(playerX, playerY, 1, 1);
    glutSwapBuffers();
    MoveCars();
    CheckCollision();
    Sleep(16);
}

// ---------- Keyboard Controls ----------
void OnSpecialKeyPress(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT:
        if (playerX > 0)
            playerX--;
        break;
    case GLUT_KEY_RIGHT:
        if (playerX < COLS - 1)
            playerX++;
        break;
    case GLUT_KEY_UP:
        if (playerY < ROWS - 1)
            playerY++;
        break;
    case GLUT_KEY_DOWN:
        if (playerY > 0)
            playerY--;
        break;
    }

    CheckCollision();

    CheckWin();
}
