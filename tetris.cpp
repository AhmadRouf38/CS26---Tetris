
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

 
const unsigned char font[36][7] = {
    {14,17,19,21,25,17,14},
    {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},
    {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},
    {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},

    {14,17,17,31,17,17,17},
    {30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31},
    {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15},
    {17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14},
    {7,2,2,2,2,18,12},
    {17,18,20,24,20,18,17},
    {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},
    {17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13},
    {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},
    {31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10},
    {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},
    {31,1,2,4,8,16,31}
};

 
void drawChar(int x, int y, char ch, int scale,
              int red, int green, int blue) {

    if (ch == ' ') return;

    if (ch == ':') {
        for (int i = 0; i < 7; i += 3) {
            for (int dy = 0; dy < scale; dy++) {
                for (int dx = 0; dx < scale; dx++) {
                    int px = x + 2 * scale + dx;
                    int py = y + i * scale + dy;

                    if (px >= 0 && px < img.W &&
                        py >= 0 && py < img.H) {

                        img.pic[py][px][0] = red;
                        img.pic[py][px][1] = green;
                        img.pic[py][px][2] = blue;
                    }
                }
            }
        }
        return;
    }

    int index = -1;

    if (ch >= '0' && ch <= '9') {
        index = ch - '0';
    }
    else if (ch >= 'A' && ch <= 'Z') {
        index = ch - 'A' + 10;
    }

    if (index == -1) return;

    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 5; col++) {

            if (font[index][row] & (1 << (4 - col))) {

                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {

                        int px = x + col * scale + dx;
                        int py = y + row * scale + dy;

                        if (px >= 0 && px < img.W &&
                            py >= 0 && py < img.H) {

                            img.pic[py][px][0] = red;
                            img.pic[py][px][1] = green;
                            img.pic[py][px][2] = blue;
                        }
                    }
                }
            }
        }
    }
}


void drawText(int x, int y, const char text[],
              int scale, int red, int green, int blue) {

    int i = 0;

    while (text[i] != '\0') {
        drawChar(x, y, text[i], scale, red, green, blue);
        x += 6 * scale;
        i++;
    }
}


void drawNumber(int x, int y, int number, int scale,
                int red, int green, int blue) {

    char digits[12];
    int count = 0;

    if (number == 0) {
        digits[count++] = '0';
    }

    while (number > 0) {
        digits[count++] = '0' + number % 10;
        number = number / 10;
    }

    int i = count - 1;

    while (i >= 0) {
        drawChar(x, y, digits[i], scale, red, green, blue);
        x += 6 * scale;
        i--;
    }
}


void fillRect(int x, int y, int width, int height,
              int red, int green, int blue) {

    for (int py = y; py < y + height; py++) {
        for (int px = x; px < x + width; px++) {

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H) {

                img.pic[py][px][0] = red;
                img.pic[py][px][1] = green;
                img.pic[py][px][2] = blue;
            }
        }
    }
}

 

void paintCell(int row, int col, int r, int g, int b) {

    int startX = col * CELL_SIZE;
    int startY = row * CELL_SIZE;

    for (int dy = 0; dy < CELL_SIZE; dy++) {
        for (int dx = 0; dx < CELL_SIZE; dx++) {

            int px = startX + dx;
            int py = startY + dy;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H) {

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

                if (boardC < 0 || boardC >= BOARD_COLS ||
                    boardR >= BOARD_ROWS) {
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


void rotateClockwise() {

    if (currentType == 3) return;

    char temp[4][5];
    char backup[4][5];

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            temp[c][3 - r] = currentShape[r][c];
        }
        temp[r][4] = '\0';
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 5; c++) {
            backup[r][c] = currentShape[r][c];
            currentShape[r][c] = temp[r][c];
        }
    }

    if (!canPlace(curRow, curCol)) {
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 5; c++) {
                currentShape[r][c] = backup[r][c];
            }
        }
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


void removeFullRows() {

    int rowsClearedThisTurn = 0;

    for (int r = BOARD_ROWS - 1; r >= 0; r--) {

        bool rowIsFull = true;

        for (int c = 0; c < BOARD_COLS; c++) {
            if (board[r][c] == 0) {
                rowIsFull = false;
                break;
            }
        }

        if (rowIsFull) {

            rowsClearedThisTurn++;

            for (int moveRow = r; moveRow > 0; moveRow--) {
                for (int c = 0; c < BOARD_COLS; c++) {
                    board[moveRow][c] = board[moveRow - 1][c];
                }
            }

            for (int c = 0; c < BOARD_COLS; c++) {
                board[0][c] = 0;
            }

            r++;
        }
    }

    if (rowsClearedThisTurn > 0) {

        int bonus[5] = {0, 100, 300, 500, 800};

        score += bonus[rowsClearedThisTurn];
        linesClearedTotal += rowsClearedThisTurn;

        cout << "Score: " << score
             << " | Lines: " << linesClearedTotal << endl;
    }
}


void handlePieceLanding() {

    freezePiece();
    removeFullRows();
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

 
void renderFrame() {

    clearBoardDisplay();

    for (int r = 0; r < BOARD_ROWS; r++) {
        for (int c = 0; c < BOARD_COLS; c++) {

            if (board[r][c] != 0) {

                int colorIdx = board[r][c] - 1;

                paintCell(
                    r, c,
                    palette[colorIdx][0],
                    palette[colorIdx][1],
                    palette[colorIdx][2]
                );
            }
        }
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {

            if (currentShape[r][c] == '#') {

                paintCell(
                    curRow + r,
                    curCol + c,
                    palette[currentType][0],
                    palette[currentType][1],
                    palette[currentType][2]
                );
            }
        }
    }

    drawGridLines();
    drawText(8, 8, "SCORE", 2, 255, 255, 255);
    drawNumber(90, 8, score, 2, 255, 240, 0);

    
    drawText(8, 28, "LINES", 2, 255, 255, 255);
    drawNumber(90, 28, linesClearedTotal, 2, 0, 255, 255);

    
    if (isGameOver) {

        fillRect(30, 240, 240, 120, 15, 15, 20);

        drawText(72, 255, "GAME OVER", 3,
                 255, 0, 0);

        drawText(72, 285, "SCORE", 2,
                 255, 255, 255);

        drawNumber(155, 285, score, 2,
                   255, 240, 0);

        drawText(60, 325, "PRESS R", 2,
                 0, 255, 0);
    }
}

 
int main() {

    srand(static_cast<unsigned int>(time(0)));

    img.W = BOARD_COLS * CELL_SIZE;
    img.H = BOARD_ROWS * CELL_SIZE;

    cout << "Controls:\n"
         << "A / Left Arrow  : Move Left\n"
         << "D / Right Arrow : Move Right\n"
         << "W / Up Arrow    : Rotate\n"
         << "S / Down Arrow  : Soft Drop\n"
         << "Space           : Hard Drop\n"
         << "P               : Pause\n"
         << "R               : Restart\n"
         << "Q               : Quit\n";

    spawnNewPiece();

    renderFrame();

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

            if (is_key_pressed(265) || is_key_pressed('W')) {
                rotateClockwise();
            }

            if (is_key_pressed(32)) {

                while (canPlace(curRow + 1, curCol)) {
                    curRow++;
                    score += 2;
                }

                handlePieceLanding();
                lastDropTime = get_time();
            }

            double dropInterval =
                0.5 - (linesClearedTotal / 10) * 0.05;

            if (dropInterval < 0.1) {
                dropInterval = 0.1;
            }

            if (is_key_down(264) || is_key_down('S')) {
                dropInterval = 0.05;
            }

            if (get_time() - lastDropTime >= dropInterval) {

                if (canPlace(curRow + 1, curCol)) {
                    curRow++;
                }
                else {
                    handlePieceLanding();

                    if (isGameOver) {
                        cout << "Game Over! Final Score: "
                             << score << endl;
                    }
                }

                lastDropTime = get_time();
            }
        }

        renderFrame();
    }

    return 0;
}
