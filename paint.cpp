// Roll number: BSCS26008
#include "picture.h"
#include "helper.h"
#include "tools.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

int main() {
    img.W = 400;
    img.H = 300;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 30;
            img.pic[y][x][1] = 120;
            img.pic[y][x][2] = 220;
            x++;
        }
        y++;
    }

    line(img,10,10,390,60,255,255,255);
    rectangle(img,30,80,150,180,255,0,0);
    triangle(img,220,80,180,180,280,180,0,255,0);
    circle(img,330,200,50,0,0,0);

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    int number = 0;

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }
        if (read_number(number)) {
            border(img, number, 0, 0, 0);   // typed number is border thickness
            number = 0;
        }
         if (is_key_pressed('L')) 
         loadImage(img);
         if (is_key_pressed('G'))
          grey(img);
        if (is_key_pressed('R'))
         red(img);
        if (is_key_pressed('T'))
         tint(img);
        if (is_key_pressed('M'))
         mirror(img);
        if (is_key_pressed('B')) 
        border(img,10,0,0,0);
        if (is_key_pressed('F')) 
        frame(img,20,5,255,255,255);
        if (is_key_pressed('C'))
         crop(img,50,50,img.W-51,img.H-51);
        if (is_key_pressed('A')) 
        arc(img,200,150,60,1,255,255,255);
        if (is_key_pressed('S')) 
        shape(img,200,150,40,0,0,0);
        if (is_key_pressed('E'))
         stretch(img);
        if (is_key_pressed('Z'))
         scale(img);
        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 255;
                        img.pic[py][px][2] = 0;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/