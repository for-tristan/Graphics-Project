#define _CRT_SECURE_NO_WARNINGS   // lets Visual Studio accept sprintf

#include <windows.h>
#include <stdio.h>
#include <gl/gl.h>
#include <gl/glut.h>

//  Constants 
const int   COLS = 16;           // columns
const int   ROWS = 9;            // rows: 0 = start, 8 = goal
const int   NUM_LANES = 4;       // lanes with cars
const int   NUM_CARS = 8;        // 2 cars in each lane
const int   CELL_PX = 40;        // pixels per cell (window = 640 x 360)
const float CAR_W = 2.0f;        // car length in cells
const float CAR_H = 0.65f;       // car height in cells
const float CAR_SPEED = 0.05f;   // cells per frame (bigger = faster)
const int   START_X = 7;         // player's start column

//  Global variables 
int   playerX = START_X, playerY = 0;
float carX[NUM_CARS];                       // left edge of each car
int   carY[NUM_CARS];                       // row of each car
int   laneRows[NUM_LANES] = { 1, 3, 5, 7 };   // rows with cars (rows 2, 4, 6 = safe zones)
int   startX[NUM_CARS] = { 0, 8, 3, 11, 6, 14, 9, 1 };    // first column of each car
int   carDir[NUM_CARS] = { 1, 1, -1, -1, 1, 1, -1, -1 };  // 1 = moves right, -1 = moves left
int   score = 0;

//  Prototypes 
void InitGraphics(int argc, char* argv[]);
void SetTransformations();
void OnDisplay();
void DrawRect(float x, float y, float w, float h);
void DrawRoad();
void DrawCars();
void DrawPlayer();
void InitCars();
void MoveCars();
void OnSpecialKeyPress(int key, int x, int y);
void CheckCollision();
void CheckWin();
void ShowScore();

// main 
int main(int argc, char* argv[]) {
    InitCars();
    InitGraphics(argc, argv);
    return 0;
}

// intigraphics function(),
void InitGraphics(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(COLS * CELL_PX, ROWS * CELL_PX);
    glutCreateWindow("Road Crossing - Score: 0");
    glutDisplayFunc(OnDisplay);
    glutIdleFunc(OnDisplay);                 // the game loop
    glutSpecialFunc(OnSpecialKeyPress);      // arrow keys
    SetTransformations();
    glutMainLoop();
}
//setTransform function()
void SetTransformations() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, COLS, 0, ROWS);            // (0,0) = bottom-left
    glMatrixMode(GL_MODELVIEW);
}

//  Drawing functions (general)
void DrawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void DrawRoad() {
    //draw start&goal
    glColor3f(0.30, 0.65, 0.30);             // start and goal color dark green
    DrawRect(0, 0, COLS, 1);  
    DrawRect(0, ROWS - 1, COLS, 1);

    //draw safe zones
    glColor3f(0.56, 0.82, 0.48);             // safe zones  light green
    for (int r = 2; r < ROWS - 1; r += 2)    // rows 2, 4, 6
        DrawRect(0, r, COLS, 1);

    //draw lanes
    glColor3f(0.35, 0.36, 0.38);             // lanes gray
    for (int i = 0; i < NUM_LANES; i++)
        DrawRect(0, laneRows[i], COLS, 1);
}
// draw 8 cars(2 in each lane)
void DrawCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int dir = carDir[i];                              // 1 = right, -1 = left
        float y = carY[i] + (1.0f - CAR_H) / 2.0f;        // center the car in its row

        if (dir == 1) glColor3f(0.89, 0.29, 0.29);        // going right = red
        else          glColor3f(0.22, 0.54, 0.87);        // going left  = blue
        DrawRect(carX[i], y, CAR_W, CAR_H);
        // head lights
        glColor3f(1.0, 0.95, 0.60);                       // headlight on the FRONT end
        if (dir == 1) DrawRect(carX[i] + CAR_W - 0.2f, y + 0.1f, 0.2f, CAR_H - 0.2f);
        else          DrawRect(carX[i], y + 0.1f, 0.2f, CAR_H - 0.2f);
    }
}
// draw player
void DrawPlayer() {
    glColor3f(0.60, 0.20, 0.80);             // body = purple
    DrawRect(playerX + 0.2f, playerY + 0.05f, 0.6f, 0.55f);
    glColor3f(1.0, 0.80, 0.60);              // head = skin color
    DrawRect(playerX + 0.3f, playerY + 0.65f, 0.4f, 0.3f);
}

//  determine starting position of each car
void InitCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        carX[i] = startX[i];                               
        carY[i] = laneRows[i / 2];                         // cars 0,1 = lane 0  2,3 = lane 1 
    }
}
//move cars
void MoveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int dir = carDir[i];                               // 1 = right, -1 = left
        carX[i] += dir * CAR_SPEED;
        if (dir == 1 && carX[i] >= COLS)     carX[i] = -CAR_W;   // come back from the left
        if (dir == -1 && carX[i] <= -CAR_W)  carX[i] = COLS;     // come back from the right
    }
}

//  collision detection
void CheckCollision() {
    for (int i = 0; i < NUM_CARS; i++) {

        if (carY[i] == playerY &&
            playerX < carX[i] + CAR_W &&
            playerX + 1 > carX[i]) {

            score = 0;
            ShowScore();

            playerX = START_X;
            playerY = 0;

            return;
        }
    }
}

void CheckWin() {
    if (playerY == ROWS - 1) {
        score++;
        ShowScore();
        playerX = START_X;
        playerY = 0;
    }
}

void ShowScore() {
    char title[50];
    sprintf(title, "Road Crossing - Score: %d", score);
    glutSetWindowTitle(title);
}

// onDisplay function()
void OnDisplay() {
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    DrawRoad();
    DrawCars();
    DrawPlayer();
    glutSwapBuffers();
    MoveCars();
    CheckCollision();
    Sleep(16);                               // about 60 frames per second
}

//  Arrow keys 
void OnSpecialKeyPress(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT:  if (playerX > 0)        playerX--; break;
    case GLUT_KEY_RIGHT: if (playerX < COLS - 1) playerX++; break;
    case GLUT_KEY_UP:    if (playerY < ROWS - 1) playerY++; break;
    case GLUT_KEY_DOWN:  if (playerY > 0)        playerY--; break;
    }
    CheckCollision();
    CheckWin();
}