// Roll number: BSCS26038
// Name: Ahmad Rouf

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

Picture img;

const int roW = 20;
const int coL = 10;
const int sizE = 30;

int board[roW][coL] = {0};

char pieces[7][4][5] = {
    {
        "....",
        "XXXX",
        "....",
        "...."
    },
    {
        "X...",
        "XXX.",
        "....",
        "...."
    },
    {
        "..X.",
        "XXX.",
        "....",
        "...."
    },
    {
        "XX..",
        "XX..",
        "....",
        "...."
    },
    {
        ".XX.",
        "XX..",
        "....",
        "...."
    },
    {
        ".X..",
        "XXX.",
        "....",
        "...."
    },
    {
        "XX..",
        ".XX.",
        "....",
        "...."
    }
};

int colors[7][3] = {
    {0, 255, 255},
    {0, 0, 255},
    {255, 165, 0},
    {255, 255, 0},
    {0, 255, 0},
    {160, 32, 240},
    {255, 0, 0}
};

char active[4][5];

int currentPiece;
int pieceRow;
int pieceCol;

int score = 0;
bool gameOver = false;

void drawCell(int row, int col, int r, int g, int b)
{
    int x = col * sizE;
    int y = row * sizE;

    for (int i = 0; i < sizE; i++)
    {
        for (int j = 0; j < sizE; j++)
        {
            img.pic[y + i][x + j][0] = r;
            img.pic[y + i][x + j][1] = g;
            img.pic[y + i][x + j][2] = b;
        }
    }
}

void clearScreen()
{
    for (int r = 0; r < roW; r++)
    {
        for (int c = 0; c < coL; c++)
        {
            drawCell(r, c, 20, 20, 20);
        }
    }
}

bool positionFree(int row, int col)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (active[r][c] == 'X')
            {
                int newRow = row + r;
                int newCol = col + c;

                if (newRow < 0 || newRow >= roW ||
                    newCol < 0 || newCol >= coL)
                {
                    return false;
                }

                if (board[newRow][newCol] != 0)
                {
                    return false;
                }
            }
        }
    }

    return true;
}

void selectPiece()
{
    currentPiece = rand() % 7;

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            active[r][c] = pieces[currentPiece][r][c];
        }
    }

    pieceRow = 0;
    pieceCol = 3;

    if (!positionFree(pieceRow, pieceCol))
    {
        gameOver = true;
    }
}

void rotatePiece()
{
    char rotated[4][5];
    char oldPiece[4][5];

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            rotated[c][3 - r] = active[r][c];
        }
    }

    for (int r = 0; r < 4; r++)
    {
        rotated[r][4] = '\0';
    }

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            oldPiece[r][c] = active[r][c];
            active[r][c] = rotated[r][c];
        }
    }

    if (!positionFree(pieceRow, pieceCol))
    {
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 5; c++)
            {
                active[r][c] = oldPiece[r][c];
            }
        }
    }
}

void lockPiece()
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (active[r][c] == 'X')
            {
                int newRow = pieceRow + r;
                int newCol = pieceCol + c;

                if (newRow >= 0 && newRow < roW &&
                    newCol >= 0 && newCol < coL)
                {
                    board[newRow][newCol] = currentPiece + 1;
                }
            }
        }
    }
}

void clearroW()
{
    for (int r = roW - 1; r >= 0; r--)
    {
        bool full = true;

        for (int c = 0; c < coL; c++)
        {
            if (board[r][c] == 0)
            {
                full = false;
                break;
            }
        }

        if (full)
        {
            for (int row = r; row > 0; row--)
            {
                for (int c = 0; c < coL; c++)
                {
                    board[row][c] = board[row - 1][c];
                }
            }

            for (int c = 0; c < coL; c++)
            {
                board[0][c] = 0;
            }

            score += 100;
            r++;
        }
    }
}

void newTurn()
{
    lockPiece();
    clearroW();
    selectPiece();
}

void drawGame()
{
    clearScreen();

    for (int r = 0; r < roW; r++)
    {
        for (int c = 0; c < coL; c++)
        {
            if (board[r][c] != 0)
            {
                int color = board[r][c] - 1;

                drawCell(
                    r, c,
                    colors[color][0],
                    colors[color][1],
                    colors[color][2]
                );
            }
        }
    }

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (active[r][c] == 'X')
            {
                drawCell(
                    pieceRow + r,
                    pieceCol + c,
                    colors[currentPiece][0],
                    colors[currentPiece][1],
                    colors[currentPiece][2]
                );
            }
        }
    }
}

int main()
{
    srand(time(0));

    img.W = coL * sizE;
    img.H = roW * sizE;

    selectPiece();
    drawGame();

    double lastFall = get_time();

    while (!gameOver && display(img, 60))
    {
        if (is_key_down(263) || is_key_down('A'))
        {
            if (positionFree(pieceRow, pieceCol - 1))
            {
                pieceCol--;
            }
        }

        if (is_key_down(262) || is_key_down('D'))
        {
            if (positionFree(pieceRow, pieceCol + 1))
            {
                pieceCol++;
            }
        }

        if (is_key_pressed(265))
        {
            rotatePiece();
        }

        double speed = 0.5;

        if (is_key_down(264) || is_key_down('S'))
        {
            speed = 0.05;
        }

        if (is_key_pressed(32))
        {
            while (positionFree(pieceRow + 1, pieceCol))
            {
                pieceRow++;
            }

            newTurn();
            lastFall = get_time();
        }

        if (get_time() - lastFall >= speed)
        {
            if (positionFree(pieceRow + 1, pieceCol))
            {
                pieceRow++;
            }
            else
            {
                newTurn();
            }

            lastFall = get_time();
        }

        if (is_key_pressed('Q'))
        {
            break;
        }

        drawGame();
    }

    close_display();

    cout << "Game Over!" << endl;
    cout << "Final Score: " << score << endl;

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