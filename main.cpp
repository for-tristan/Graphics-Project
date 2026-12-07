#define _CRT_SECURE_NO_WARNINGS   // safety line for sprintf (not in the slides)
#include <windows.h>
#include <stdio.h>
#include <gl/gl.h>
#include <gl/glut.h>

// ---------- Constants ----------
const int COLS = 16;          // grid columns (0..15)
const int ROWS = 7;           // grid rows (0..6)
const int NUM_CARS = 8;       // 4 lanes x 2 cars
const int CAR_W = 2;          // every car is 2 cells wide
const int START_X = 7;        // player's start column

// ---------- Global variables ----------
int playerX = START_X, playerY = 0;       // player cell (row 0 = start)
int carX[NUM_CARS], carRow[NUM_CARS];     // left cell and row of each car
int laneRows[4] = {1, 2, 4, 5};           // rows that contain cars (row 3 = safe zone)
int score = 0;

// ---------- Prototypes ----------
void InitGraphics(int argc, char* argv[]);
void SetTransformations();
void OnDisplay();
void DrawRect(int x, int y, int w, int h);
void DrawRoad();
void DrawCars();
void InitCars();
void MoveCars();
void OnSpecialKeyPress(int key, int x, int y);
void CheckCollision();
void CheckWin();
void ShowScore();

// ---------- main ----------
int main(int argc, char* argv[]) {
    InitCars();                            // put the cars in their first places
    InitGraphics(argc, argv);
    return 0;
}

// ---------- Window setup ----------
void InitGraphics(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(640, 280);          // 16 x 7 cells, 40 px each
    glutCreateWindow("Road Crossing - Score: 0");
    glutDisplayFunc(OnDisplay);
    glutIdleFunc(OnDisplay);               // the game loop
    glutSpecialFunc(OnSpecialKeyPress);    // arrow keys
    SetTransformations();
    glutMainLoop();
}

void SetTransformations() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, COLS, 0, ROWS);          // 16 x 7 grid, (0,0) = bottom-left
    glMatrixMode(GL_MODELVIEW);
}

// ---------- Drawing ----------
void DrawRect(int x, int y, int w, int h) {
    glBegin(GL_QUADS);
    glVertex2i(x, y);
    glVertex2i(x + w, y);
    glVertex2i(x + w, y + h);
    glVertex2i(x, y + h);
    glEnd();
}

void DrawRoad() {
    glColor3f(0.42, 0.75, 0.35);           // start and goal = green
    DrawRect(0, 0, COLS, 1);               // row 0
    DrawRect(0, 6, COLS, 1);               // row 6
    glColor3f(0.56, 0.82, 0.48);           // safe zone = light green
    DrawRect(0, 3, COLS, 1);               // row 3
    glColor3f(0.35, 0.36, 0.38);           // road = gray
    DrawRect(0, 1, COLS, 2);               // rows 1 and 2
    DrawRect(0, 4, COLS, 2);               // rows 4 and 5
}

void DrawCars() {
    glColor3f(0.89, 0.29, 0.29);           // cars = red
    for (int i = 0; i < NUM_CARS; i++)
        DrawRect(carX[i], carRow[i], CAR_W, 1);
}

// ---------- Cars ----------
void InitCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        carRow[i] = laneRows[i / 2];                   // 2 cars per lane
        carX[i] = ((i % 2) * 8 + (i / 2) * 3) % COLS;  // spread them out
    }
}

void MoveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int dir = (carRow[i] % 2 == 1) ? 1 : -1;       // odd row = right, even row = left
        carX[i] += dir;
        if (dir == 1 && carX[i] >= COLS)               // left the screen on the right
            carX[i] = -CAR_W;                          // come back from the left
        if (dir == -1 && carX[i] <= -CAR_W)            // left the screen on the left
            carX[i] = COLS;                            // come back from the right
    }
}

// ---------- Game rules ----------
void CheckCollision() {
    for (int i = 0; i < NUM_CARS; i++) {
        if (carRow[i] == playerY && playerX >= carX[i] && playerX < carX[i] + CAR_W) {
            playerX = START_X;                         // hit: back to the start
            playerY = 0;
        }
    }
}

void CheckWin() {
    if (playerY == ROWS - 1) {                         // reached the goal row
        score++;
        ShowScore();
        playerX = START_X;                             // start again
        playerY = 0;
    }
}

void ShowScore() {
    char title[50];
    sprintf(title, "Road Crossing - Score: %d", score);
    glutSetWindowTitle(title);
}

// ---------- Called again and again by GLUT ----------
void OnDisplay() {
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    DrawRoad();
    DrawCars();

    glColor3f(1, 0.83, 0);                             // player = yellow
    DrawRect(playerX, playerY, 1, 1);

    glutSwapBuffers();
    MoveCars();
    CheckCollision();
    Sleep(200);                                        // smaller = faster cars
}

// ---------- Arrow keys ----------
void OnSpecialKeyPress(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT:  if (playerX > 0)        playerX--; break;
    case GLUT_KEY_RIGHT: if (playerX < COLS - 1) playerX++; break;
    case GLUT_KEY_UP:    if (playerY < ROWS - 1) playerY++; break;
    case GLUT_KEY_DOWN:  if (playerY > 0)        playerY--; break;
    }
    CheckCollision();                                  // did I walk into a car?
    CheckWin();                                        // did I reach the goal?
}