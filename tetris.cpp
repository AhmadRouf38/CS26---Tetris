// Roll number: BSCS26038
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

void drawBlock(int startX, int startY, unsigned char r, unsigned char g, unsigned char b) {
    for (int y = startY; y < startY + 30; y++) {
        for (int x = startX; x < startX + 30; x++) {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
        }
    }
}

int main() {
    img.W = 300;
    img.H = 600;

    int blockX = 120; 
    int blockY = 0;    
    double lastFall = get_time();

    while (display(img, 60)) {
        if (is_key_pressed('Q')) close_display();

        
        if (is_key_pressed(263) && blockX > 0) {
            blockX -= 30;
        }
        if (is_key_pressed(262) && blockX < img.W - 30) {
            blockX += 30;
        }

         
        if (get_time() - lastFall >= 0.5) {
            if (blockY < img.H - 30) {
                blockY += 30;
            }
            lastFall = get_time();
        }

        
        for (int y = 0; y < img.H; y++) {
            for (int x = 0; x < img.W; x++) {
                img.pic[y][x][0] = 20;
                img.pic[y][x][1] = 20;
                img.pic[y][x][2] = 30;
            }
        }

        
        drawBlock(blockX, blockY, 0, 240, 240);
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
