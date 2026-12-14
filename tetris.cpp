// Roll number: BSCS26038
// Name : Ahmad Rouf 
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;
const int ROWS = 20;
const int COLS = 10;
const int SIZE = 30;

void drawCell(int row, int col, unsigned char r, unsigned char g, unsigned char b) {
    int startX = col * SIZE + 1;
    int startY = row * SIZE + 1;
    for (int y = startY; y < startY + SIZE - 2; y++) {
        for (int x = startX; x < startX + SIZE - 2; x++) {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
        }
    }
}

int main() {
    img.W = COLS * SIZE;
    img.H = ROWS * SIZE;

    int board[ROWS][COLS] = {0};
    int curRow = 0;
    int curCol = 4;
    double lastFall = get_time();

    while (display(img, 60)) {
        if (is_key_pressed('Q')) close_display();

        if (is_key_pressed(263) && curCol > 0 && board[curRow][curCol - 1] == 0) {
            curCol--;
        }
        if (is_key_pressed(262) && curCol < COLS - 1 && board[curRow][curCol + 1] == 0) {
            curCol++;
        }

        double speed = is_key_down(264) ? 0.05 : 0.5;
        if (get_time() - lastFall >= speed) {
            if (curRow + 1 < ROWS && board[curRow + 1][curCol] == 0) {
                curRow++;
            } else {
                board[curRow][curCol] = 1;
                curRow = 0;
                curCol = 4;
            }
            lastFall = get_time();
        }

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (board[r][c] == 1) {
                    drawCell(r, c, 240, 160, 0);
                } else {
                    drawCell(r, c, 20, 20, 30);
                }
            }
        }

        drawCell(curRow, curCol, 0, 240, 240);
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
