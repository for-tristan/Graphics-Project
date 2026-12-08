
#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <stdio.h>
#include <gl/gl.h>
#include <gl/glut.h>

// ---------- Constants ----------

const int COLS = 16;               // Number of columns
const int ROWS = 17;               // Number of rows
const int NUM_CARS = 24;           // 12 lanes x 2 cars
const int CAR_W = 1;               // Car width
const float CAR_H = 0.65f;         // Car height (65% of lane)
const int START_X = 7;             // Player starting column

// ---------- Global Variables ----------

// Player position
int playerX = START_X;
int playerY = 0;
// Car positions
float carX[NUM_CARS];
int carRow[NUM_CARS];
// Traffic lane rows
int laneRows[12] = {
    1, 2, 3,
    5, 6, 7,
    9, 10, 11,
    13, 14, 15
};

// Game score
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
    InitCars();                    // Initialize car positions
    InitGraphics(argc, argv);      // Initialize graphics window
    return 0;
}

// ---------- Window Setup ----------

void InitGraphics(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(640, 680);  // 16 columns x 17 rows
    glutCreateWindow("Road Crossing - Score: 0");
    glutDisplayFunc(OnDisplay);    // Drawing function
    glutIdleFunc(OnDisplay);       // Continuously update the game
    glutSpecialFunc(OnSpecialKeyPress); // Arrow key controls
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

// Draws a rectangle using position, width and height
void DrawRect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

// Draws the road and all safe zones
void DrawRoad() {
    // Start and finish zones
    glColor3f(0.42, 0.75, 0.35);
    DrawRect(0, 0, COLS, 1);        // Starting zone
    DrawRect(0, 16, COLS, 1);       // Finish zone
    // Three intermediate safe zones
    glColor3f(0.56, 0.82, 0.48);
    DrawRect(0, 4, COLS, 1);        // Safe zone 2
    DrawRect(0, 8, COLS, 1);        // Safe zone 3
    DrawRect(0, 12, COLS, 1);       // Safe zone 4
    // Traffic areas
    glColor3f(0.35, 0.36, 0.38);
    DrawRect(0, 1, COLS, 3);        // Traffic area 1
    DrawRect(0, 5, COLS, 3);        // Traffic area 2
    DrawRect(0, 9, COLS, 3);        // Traffic area 3
    DrawRect(0, 13, COLS, 3);       // Traffic area 4
}

// Draws all 24 cars
void DrawCars() {
    glColor3f(0.89, 0.29, 0.29);   // Red cars
    for (int i = 0; i < NUM_CARS; i++) {
        // Center the car vertically inside its lane
        float carY = carRow[i] + (1.0f - CAR_H) / 2.0f;
        // Draw the car
        DrawRect(carX[i], carY, CAR_W, CAR_H);
    }
}

// ---------- Cars ----------

// Initializes all car positions
void InitCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Assign two cars to each traffic lane
        carRow[i] = laneRows[i / 2];
        // Spread cars across the road
        carX[i] = ((i % 2) * 8 + (i / 2) * 3) % COLS;
    }
}

// Moves cars smoothly
void MoveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
      // Odd rows move right, even rows move left
        int dir = (carRow[i] % 2 == 1) ? 1 : -1;
        // Move car by a small decimal amount
        carX[i] += dir * 0.05f;
    // If car leaves from the right side
        if (dir == 1 && carX[i] >= COLS) {
            carX[i] = -CAR_W;
        }
        // If car leaves from the left side
        if (dir == -1 && carX[i] <= -CAR_W) {
            carX[i] = COLS;
        }
    }
}

// ---------- Game Rules ----------

// Checks if a car hits the player
void CheckCollision() {
    for (int i = 0; i < NUM_CARS; i++) {
        // Check if the player and car overlap
        if (carRow[i] == playerY &&
            playerX < carX[i] + CAR_W &&
            playerX + 1 > carX[i]) {
            score = 0;               // Reset score
            playerX = START_X;       // Return to starting column
            playerY = 0;             // Return to starting row
            ShowScore();             // Update window title
            return;
        }
    }
}

// Checks if the player reaches the finish
void CheckWin() {
    if (playerY == ROWS - 1) {
        score++;                     // Increase score
        ShowScore();                 // Update window title
        playerX = START_X;           // Return to starting column
        playerY = 0;                 // Return to starting row
    }
}

// Updates the score in the window title
void ShowScore() {
    char title[50];
    sprintf(title, "Road Crossing - Score: %d", score);
    glutSetWindowTitle(title);
}

// ---------- Display / Game Loop ----------

void OnDisplay() {
    glClearColor(1, 1, 1, 1);       // White background
    glClear(GL_COLOR_BUFFER_BIT);    // Clear previous frame
    // Draw the road
    DrawRoad();
    // Draw all cars
    DrawCars();
    // Draw the player in yellow
    glColor3f(1, 0.83, 0);
    DrawRect(playerX, playerY, 1, 1);
    glutSwapBuffers();               // Display the frame
    MoveCars();                      // Move cars smoothly
    CheckCollision();                // Check for collisions
    Sleep(16);                       // Approximately 60 updates per second
}
// ---------- Arrow Keys ----------

// Handles player movement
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
    CheckCollision();                // Check if player hits a car
    CheckWin();                      // Check if player reaches finish
}
