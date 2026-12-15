 // Roll number: 26038
 //Name : Ahmad Rouf
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

Picture img;

const int BOARD_ROWS = 20;
const int BOARD_COLS = 10;
const int CELL_SIZE = 30;

int board[BOARD_ROWS][BOARD_COLS] = {0};

char shapes[7][4][5] = {
    {
        "....",
        "####",
        "....",
        "...."
    },
    {
        "#...",
        "###.",
        "....",
        "...."
    },
    {
        "..#.",
        "###.",
        "....",
        "...."
    },
    {
        ".##.",
        ".##.",
        "....",
        "...."
    },
    {
        ".##.",
        "##..",
        "....",
        "...."
    },
    {
        ".#..",
        "###.",
        "....",
        "...."
    },
    {
        "##..",
        ".##.",
        "....",
        "...."
    }
};

int palette[7][3] = {
    {0, 240, 240},
    {0, 80, 240},
    {240, 160, 0},
    {240, 240, 0},
    {0, 220, 0},
    {170, 0, 240},
    {240, 0, 0}
};

char currentShape[4][5];
int currentType = 0;
int curRow = 0;
int curCol = 3;

int score = 0;
int linesClearedTotal = 0;
bool isGameOver = false;
bool isPaused = false;

void paintCell(int row, int col, int r, int g, int b) {
    int startX = col * CELL_SIZE;
    int startY = row * CELL_SIZE;

    for (int dy = 0; dy < CELL_SIZE; dy++) {
        for (int dx = 0; dx < CELL_SIZE; dx++) {
            int px = startX + dx;
            int py = startY + dy;
            if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }
        }
    }
}

void clearBoardDisplay() {
    for (int r = 0; r < BOARD_ROWS; r++) {
        for (int c = 0; c < BOARD_COLS; c++) {
            paintCell(r, c, 22, 22, 28);
        }
    }
}

void drawGridLines() {
    for (int x = 0; x < img.W; x += CELL_SIZE) {
        for (int y = 0; y < img.H; y++) {
            img.pic[y][x][0] = 55;
            img.pic[y][x][1] = 55;
            img.pic[y][x][2] = 65;
        }
    }

    for (int y = 0; y < img.H; y += CELL_SIZE) {
        for (int x = 0; x < img.W; x++) {
            img.pic[y][x][0] = 55;
            img.pic[y][x][1] = 55;
            img.pic[y][x][2] = 65;
        }
    }
}

bool canPlace(int testRow, int testCol) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (currentShape[r][c] == '#') {
                int boardR = testRow + r;
                int boardC = testCol + c;

                if (boardC < 0 || boardC >= BOARD_COLS || boardR >= BOARD_ROWS) {
                    return false;
                }

                if (boardR >= 0 && board[boardR][boardC] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void spawnNewPiece() {
    currentType = rand() % 7;

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 5; c++) {
            currentShape[r][c] = shapes[currentType][r][c];
        }
    }

    curRow = 0;
    curCol = 3;

    if (!canPlace(curRow, curCol)) {
        isGameOver = true;
    }
}

 

void freezePiece() {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (currentShape[r][c] == '#') {
                int boardR = curRow + r;
                int boardC = curCol + c;

                if (boardR >= 0 && boardR < BOARD_ROWS &&
                    boardC >= 0 && boardC < BOARD_COLS) {
                    board[boardR][boardC] = currentType + 1;
                }
            }
        }
    }
}

 
void handlePieceLanding() {
    freezePiece();
    spawnNewPiece();
}

void resetBoard() {
    for (int r = 0; r < BOARD_ROWS; r++) {
        for (int c = 0; c < BOARD_COLS; c++) {
            board[r][c] = 0;
        }
    }
    score = 0;
    linesClearedTotal = 0;
    isGameOver = false;
    isPaused = false;
    spawnNewPiece();
}
 

   


int main() {
    srand(static_cast<unsigned int>(time(0)));

    img.W = BOARD_COLS * CELL_SIZE;
    img.H = BOARD_ROWS * CELL_SIZE;

     

    spawnNewPiece();
    

    double lastDropTime = get_time();

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
            break;
        }

        if (is_key_pressed('R')) {
            resetBoard();
            lastDropTime = get_time();
        }

        if (is_key_pressed('P') && !isGameOver) {
            isPaused = !isPaused;
        }

        if (!isGameOver && !isPaused) {
            if (is_key_pressed(263) || is_key_pressed('A')) {
                if (canPlace(curRow, curCol - 1)) {
                    curCol--;
                }
            }

            if (is_key_pressed(262) || is_key_pressed('D')) {
                if (canPlace(curRow, curCol + 1)) {
                    curCol++;
                }
            }

            
            


            if (is_key_pressed(32)) {
                while (canPlace(curRow + 1, curCol)) {
                    curRow++;
                    score += 2;
                }
                handlePieceLanding();
                lastDropTime = get_time();
            }

            double dropInterval = 0.5 - (linesClearedTotal / 10) * 0.05;
            if (dropInterval < 0.1) dropInterval = 0.1;

            if (is_key_down(264) || is_key_down('S')) {
                dropInterval = 0.05;
            }

            if (get_time() - lastDropTime >= dropInterval) {
                if (canPlace(curRow + 1, curCol)) {
                    curRow++;
                }  
                     
                }
                lastDropTime = get_time();
            }
        }
}

  
