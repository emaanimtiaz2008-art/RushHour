// ============================================================
// RUSH HOUR - Programming Fundamentals project
// Uses simple variables, arrays, loops, functions and pointers.
// Controls:
//   Arrow keys = move taxi
//   SPACE      = pick up a passenger / drop at destination
//   ESC        = quit
//   1          = show leaderboard from the menu
//   2          = random taxi colour
//   3          = yellow taxi
//   4          = red taxi
// ============================================================

#include "util.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int ROWS = 20;
const int COLS = 20;
const int CELL = 35;
const int BOARD_X = 90;
const int BOARD_Y = 55;
const int MAX_PASSENGERS = 5;
const int MAX_CARS = 5;

int board[ROWS][COLS];                 // 1 = road, 0 = building
int taxiRow = 0, taxiCol = 0;
int taxiColour = 0;                    // 0 = yellow, 1 = red
int score = 0;
int secondsLeft = 180;
int timerTicks = 0;
int carMoveTicks = 0;
int carsOnBoard = 3;
int gameState = 0;                     // 0 menu, 1 name entry, 2 playing, 3 finished
int passengerCount = 3;
int passengerRow[MAX_PASSENGERS];
int passengerCol[MAX_PASSENGERS];
int passengerActive[MAX_PASSENGERS];
int passengerPicked[MAX_PASSENGERS];
int destinationRow = -1, destinationCol = -1;
int otherCarRow[MAX_CARS];
int otherCarCol[MAX_CARS];
int otherCarDirection[MAX_CARS];
int otherCarActive[MAX_CARS];
int nameLength = 0;
char playerName[30] = "";
string message = "Choose a taxi to start!";
bool showScores = false;
bool gameWon = false;

// ------------------------------------------------------------
// Small helper functions
// ------------------------------------------------------------
int randomNumber(int low, int high) {
    return low + rand() % (high - low + 1);
}

bool insideBoard(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}

bool isRoad(int r, int c) {
    if (!insideBoard(r, c)) return false;
    return board[r][c] == 1;
}

bool carAt(int r, int c) {
    int i;
    for (i = 0; i < carsOnBoard; i++) {
        if (otherCarActive[i] && otherCarRow[i] == r && otherCarCol[i] == c)
            return true;
    }
    return false;
}

bool passengerAt(int r, int c) {
    int i;
    for (i = 0; i < passengerCount; i++) {
        if (passengerActive[i] && !passengerPicked[i] &&
            passengerRow[i] == r && passengerCol[i] == c)
            return true;
    }
    return false;
}

void makeBoard() {
    int r, c;
    // Connected road pattern: rows/columns in groups of three.
    // About 65% of the board is road and the remaining cells are buildings.
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (r % 3 == 0 || c % 3 == 0 ||
                (r % 3 == 1 && c % 3 == 1))
                board[r][c] = 1;
            else
                board[r][c] = 0;
        }
    }
}

void randomRoadPosition(int* r, int* c) {
    do {
        *r = randomNumber(0, ROWS - 1);
        *c = randomNumber(0, COLS - 1);
    } while (!isRoad(*r, *c));
}

void placePassengers() {
    int i, r, c;
    passengerCount = randomNumber(3, 5);

    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengerActive[i] = 0;
        passengerPicked[i] = 0;
    }

    for (i = 0; i < passengerCount; i++) {
        do {
            randomRoadPosition(&r, &c);
        } while ((r == taxiRow && c == taxiCol) || carAt(r, c) ||
                 passengerAt(r, c));
        passengerRow[i] = r;
        passengerCol[i] = c;
        passengerActive[i] = 1;
        passengerPicked[i] = 0;
    }
}

void placeCars() {
    int i, r, c;
    for (i = 0; i < MAX_CARS; i++) otherCarActive[i] = 0;

    for (i = 0; i < carsOnBoard; i++) {
        do {
            randomRoadPosition(&r, &c);
        } while ((r == taxiRow && c == taxiCol) || carAt(r, c) ||
                 passengerAt(r, c));
        otherCarRow[i] = r;
        otherCarCol[i] = c;
        otherCarDirection[i] = randomNumber(0, 3);
        otherCarActive[i] = 1;
    }
}

void setDestination() {
    int r, c;
    do {
        randomRoadPosition(&r, &c);
    } while ((r == taxiRow && c == taxiCol) || carAt(r, c));
    destinationRow = r;
    destinationCol = c;
}

void startGame() {
    makeBoard();
    taxiRow = 0;
    taxiCol = 0;
    taxiColour = (taxiColour == 2) ? randomNumber(0, 1) : taxiColour;
    score = 0;
    secondsLeft = 180;
    timerTicks = 0;
    carMoveTicks = 0;
    carsOnBoard = 3;
    destinationRow = -1;
    destinationCol = -1;
    placeCars();
    placePassengers();
    gameState = 2;
    message = "Find a passenger. Stand next to them and press SPACE.";
}

void drawText(float x, float y, string s, float* colour) {
    DrawString(x, y, s, colour);
}

void drawTaxi(int r, int c) {
    int x = BOARD_X + c * CELL;
    int y = BOARD_Y + (ROWS - 1 - r) * CELL;
    float* body = (taxiColour == 0) ? colors[YELLOW] : colors[RED];
    DrawRoundRect(x + 5, y + 7, CELL - 10, CELL - 14, body, 5);
    DrawRectangle(x + 10, y + 13, CELL - 20, CELL - 26, colors[BLACK]);
    DrawCircle(x + 10, y + 7, 3, colors[BLACK]);
    DrawCircle(x + CELL - 10, y + 7, 3, colors[BLACK]);
}

void drawOtherCar(int r, int c, int index) {
    int x = BOARD_X + c * CELL;
    int y = BOARD_Y + (ROWS - 1 - r) * CELL;
    float* body = colors[BLUE];
    if (index % 3 == 1) body = colors[GREEN];
    if (index % 3 == 2) body = colors[ORANGE];
    DrawRoundRect(x + 6, y + 7, CELL - 12, CELL - 14, body, 5);
    DrawRectangle(x + 11, y + 13, CELL - 22, CELL - 26, colors[LIGHT_BLUE]);
    DrawCircle(x + 10, y + 7, 3, colors[BLACK]);
    DrawCircle(x + CELL - 10, y + 7, 3, colors[BLACK]);
}

void drawPerson(int r, int c, bool destination) {
    int x = BOARD_X + c * CELL + CELL / 2;
    int y = BOARD_Y + (ROWS - 1 - r) * CELL + CELL / 2;
    float* colour = destination ? colors[GREEN] : colors[BLACK];
    DrawCircle(x, y + 7, 5, colour);
    DrawLine(x, y + 2, x, y - 8, 3, colour);
    DrawLine(x, y - 2, x - 6, y - 8, 2, colour);
    DrawLine(x, y - 2, x + 6, y - 8, 2, colour);
    DrawLine(x, y - 8, x - 5, y - 15, 2, colour);
    DrawLine(x, y - 8, x + 5, y - 15, 2, colour);
}

void drawBoard() {
    int r, c, i;
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            int x = BOARD_X + c * CELL;
            int y = BOARD_Y + (ROWS - 1 - r) * CELL;
            if (board[r][c] == 1)
                DrawRectangle(x, y, CELL - 1, CELL - 1, colors[WHITE]);
            else
                DrawRectangle(x, y, CELL - 1, CELL - 1, colors[BLACK]);
            DrawRectangle(x, y, CELL - 1, 1, colors[GRAY]);
            DrawRectangle(x, y, 1, CELL - 1, colors[GRAY]);
        }
    }

    if (destinationRow >= 0)
        drawPerson(destinationRow, destinationCol, true);

    for (i = 0; i < passengerCount; i++) {
        if (passengerActive[i] && !passengerPicked[i])
            drawPerson(passengerRow[i], passengerCol[i], false);
    }

    for (i = 0; i < carsOnBoard; i++) {
        if (otherCarActive[i])
            drawOtherCar(otherCarRow[i], otherCarCol[i], i);
    }

    drawTaxi(taxiRow, taxiCol);
}

void readLeaderboard() {
    ifstream file("highscores.txt");
    string n;
    int s;
    cout << "\n----- TOP SCORES -----\n";
    if (!file) {
        cout << "No scores saved yet.\n";
    } else {
        int count = 0;
        while (file >> n >> s && count < 5) {
            cout << count + 1 << ". " << n << " - " << s << "\n";
            count++;
        }
        if (count == 0) cout << "No scores saved yet.\n";
    }
    file.close();
    cout << "----------------------\n";
}

void saveScore() {
    string names[6];
    int scores[6];
    int count = 0, i, j;
    ifstream inFile("highscores.txt");

    while (count < 5 && inFile >> names[count] >> scores[count])
        count++;
    inFile.close();

    names[count] = playerName;
    scores[count] = score;
    count++;

    // Sort highest score first.
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            if (scores[j] > scores[i]) {
                int tempScore = scores[i];
                scores[i] = scores[j];
                scores[j] = tempScore;
                string tempName = names[i];
                names[i] = names[j];
                names[j] = tempName;
            }
        }
    }

    ofstream outFile("highscores.txt");
    for (i = 0; i < count && i < 5; i++)
        outFile << names[i] << " " << scores[i] << "\n";
    outFile.close();
}

void finishGame() {
    if (gameState != 2) return;
    gameWon = (score >= 100);
    saveScore();
    gameState = 3;
    if (gameWon) message = "YOU WIN! You scored 100 or more points.";
    else message = "Time is over! Try again to reach 100 points.";
}

void moveTaxi(int* row, int* col, int dr, int dc) {
    int newRow = *row + dr;
    int newCol = *col + dc;

    if (!isRoad(newRow, newCol)) {
        score -= (taxiColour == 0) ? 4 : 2;
        message = "You hit a building! Points deducted.";
        return;
    }

    if (carAt(newRow, newCol)) {
        score -= (taxiColour == 0) ? 2 : 3;
        message = "You hit another car! Points deducted.";
        return;
    }

    *row = newRow;
    *col = newCol;
    message = "Keep driving!";
}

void moveOtherCars() {
    int i, tries, direction, newRow, newCol;
    for (i = 0; i < carsOnBoard; i++) {
        if (!otherCarActive[i]) continue;

        // Try a few directions so moving cars do not stop at a building.
        for (tries = 0; tries < 4; tries++) {
            direction = randomNumber(0, 3);
            newRow = otherCarRow[i];
            newCol = otherCarCol[i];

            if (direction == 0) newRow--;
            if (direction == 1) newRow++;
            if (direction == 2) newCol--;
            if (direction == 3) newCol++;

            if (isRoad(newRow, newCol) &&
                !(newRow == taxiRow && newCol == taxiCol)) {
                otherCarRow[i] = newRow;
                otherCarCol[i] = newCol;
                otherCarDirection[i] = direction;
                break;
            }
        }
    }
}

void checkPassengerCollision() {
    if (passengerAt(taxiRow, taxiCol)) {
        score -= 5;
        message = "You hit a person! 5 points deducted.";
        // Move the passenger to another free road square.
        int i;
        for (i = 0; i < passengerCount; i++) {
            if (passengerActive[i] && !passengerPicked[i] &&
                passengerRow[i] == taxiRow && passengerCol[i] == taxiCol) {
                randomRoadPosition(&passengerRow[i], &passengerCol[i]);
                break;
            }
        }
    }
}

void useSpacebar() {
    int i;
    if (destinationRow >= 0) {
        if (taxiRow == destinationRow && taxiCol == destinationCol) {
            score += 10;
            destinationRow = -1;
            destinationCol = -1;
            message = "Passenger delivered! +10 points.";
            placePassengers();
            if (score >= 100) finishGame();
        } else {
            message = "Take the passenger to the green destination first.";
        }
        return;
    }

    for (i = 0; i < passengerCount; i++) {
        if (passengerActive[i] && !passengerPicked[i]) {
            int distance = ABS(taxiRow - passengerRow[i]) +
                           ABS(taxiCol - passengerCol[i]);
            if (distance == 1 || distance == 0) {
                passengerPicked[i] = 1;
                setDestination();
                message = "Passenger picked up! Go to the green destination.";
                return;
            }
        }
    }
    message = "Move next to a waiting passenger, then press SPACE.";
}

void drawMenu() {
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawText(300, 735, "RUSH HOUR - TAXI DRIVER", colors[YELLOW]);
    drawText(270, 660, "1. View leaderboard", colors[WHITE]);
    drawText(270, 615, "2. Random taxi colour", colors[WHITE]);
    drawText(270, 570, "3. Yellow taxi", colors[WHITE]);
    drawText(270, 525, "4. Red taxi", colors[WHITE]);
    drawText(270, 455, "After choosing a taxi, enter your name.", colors[LIGHT_BLUE]);
    drawText(270, 405, "Arrow keys: drive     SPACE: pick up / drop off", colors[WHITE]);
    drawText(270, 355, "Deliver passengers and score 100 points in 3 minutes.", colors[WHITE]);
    drawText(270, 305, "Press ESC to exit.", colors[WHITE]);
    if (showScores) {
        drawText(350, 220, "Leaderboard is shown in the terminal.", colors[GREEN]);
    }
    glutSwapBuffers();
}

void GameDisplay() {
    glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameState == 0) {
        drawMenu();
        return;
    }

    if (gameState == 1) {
        drawText(300, 650, "ENTER YOUR NAME", colors[YELLOW]);
        drawText(300, 590, string(playerName), colors[WHITE]);
        drawText(300, 520, "Press ENTER to start. BACKSPACE removes a letter.", colors[WHITE]);
        drawText(300, 470, "Use one word for your name in the leaderboard.", colors[LIGHT_BLUE]);
        glutSwapBuffers();
        return;
    }

    if (gameState == 2 || gameState == 3) {
        drawBoard();
        drawText(90, 815, "RUSH HOUR", colors[YELLOW]);
        drawText(300, 815, "Player: " + string(playerName), colors[WHITE]);
        drawText(590, 815, "Score: " + Num2Str(score), colors[GREEN]);
        drawText(810, 815, "Time: " + Num2Str(secondsLeft), colors[WHITE]);
        drawText(90, 20, message, colors[YELLOW]);
        drawText(720, 20, "SPACE = action", colors[WHITE]);
        if (gameState == 3) {
            drawText(350, 420, gameWon ? "YOU WIN!" : "TIME UP!", colors[YELLOW]);
            drawText(300, 380, "Press ESC to close the game.", colors[WHITE]);
        }
    }
    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y) {
    if (gameState != 2) return;

    if (key == GLUT_KEY_LEFT) moveTaxi(&taxiRow, &taxiCol, 0, -1);
    else if (key == GLUT_KEY_RIGHT) moveTaxi(&taxiRow, &taxiCol, 0, 1);
    else if (key == GLUT_KEY_UP) moveTaxi(&taxiRow, &taxiCol, -1, 0);
    else if (key == GLUT_KEY_DOWN) moveTaxi(&taxiRow, &taxiCol, 1, 0);

    checkPassengerCollision();
    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y) {
    if (key == KEY_ESC) exit(0);

    if (gameState == 0) {
        if (key == '1') {
            readLeaderboard();
            showScores = true;
        } else if (key == '2') {
            taxiColour = 2;
            gameState = 1;
            nameLength = 0;
            playerName[0] = '\0';
        } else if (key == '3') {
            taxiColour = 0;
            gameState = 1;
            nameLength = 0;
            playerName[0] = '\0';
        } else if (key == '4') {
            taxiColour = 1;
            gameState = 1;
            nameLength = 0;
            playerName[0] = '\0';
        }
    } else if (gameState == 1) {
        if (key == 13 && nameLength > 0) {
            startGame();
        } else if (key == 8 && nameLength > 0) {
            nameLength--;
            playerName[nameLength] = '\0';
        } else if (key >= 32 && key <= 126 && nameLength < 28) {
            playerName[nameLength] = key;
            nameLength++;
            playerName[nameLength] = '\0';
        }
    } else if (gameState == 2) {
        if (key == ' ') useSpacebar();
    }

    glutPostRedisplay();
}

void Timer(int unused) {
    if (gameState == 2) {
        timerTicks++;
        carMoveTicks++;

        if (carMoveTicks >= 5) {
            moveOtherCars();
            carMoveTicks = 0;
        }

        if (timerTicks >= 10) {
            secondsLeft--;
            timerTicks = 0;
            if (secondsLeft <= 0) finishGame();
        }
    }

    glutPostRedisplay();
    glutTimerFunc(100, Timer, 0);
}

void MouseMoved(int x, int y) {
    glutPostRedisplay();
}

void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseClicked(int button, int state, int x, int y) {
    glutPostRedisplay();
}

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char* argv[]) {
    int windowWidth = 1020;
    int windowHeight = 840;

    InitRandomizer();
    srand((unsigned int)time(0));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Rush Hour - Taxi Driver");
    SetCanvasSize(windowWidth, windowHeight);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutTimerFunc(100, Timer, 0);

    glutMainLoop();
    return 0;
}
