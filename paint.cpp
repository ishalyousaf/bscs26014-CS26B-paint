#include "picture.h"
#include "helper.h"
#include <math.h>
#include "raylib.h"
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

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    int startX = 0;
    int startY = 0;
    bool firstPoint = true;
    int arcX = 0;
    int arcY = 0;
    bool firstArcClick = true;
    int cropX1 = 0;
    int cropY1 = 0;
    bool firstCropClick = true;

    char message[100] = "";
    bool textPlaced = false;

    int numberToDraw = 0;
    bool numberReady = false;

    while (display(img, 60)) {

        if (is_key_pressed('Z')) {
            undo(img);
        }

        if (is_key_pressed('X')) {
            redo(img);
        }

        if (is_mouse_right_pressed()) {
            Position pos = get_mouse_pos();

            if (pos.x >= 0 && pos.x < img.W && pos.y >= 0 && pos.y < img.H) {

                if (firstPoint == true) {
                    startX = pos.x;
                    startY = pos.y;
                    firstPoint = false;
                }
                else {
                    save_undo(img);
                    line(img, startX, startY, pos.x, pos.y, 255, 255, 255);
                    firstPoint = true;
                }
            }
        }

        if (is_key_pressed('G')) {
            save_undo(img);
            grey(img);
        }

        if (is_key_pressed('D')) {
            save_undo(img);
            red(img);
        }

       /* if (is_key_down('R') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            rectangle(img, pos.x - 50, pos.y - 35, pos.x + 50, pos.y + 35, 255, 255, 255);
        }

        if (is_key_down('C') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            circle(img, pos.x, pos.y, 50, 255, 255, 255);
        }

        if (is_key_down('T') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            triangle(img, pos.x, pos.y - 40, pos.x - 50, pos.y + 40, pos.x + 50, pos.y + 40, 255, 255, 255);
        }*/
        if (is_key_down('R') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            save_undo(img);
            shape(img, pos.x, pos.y, 'R');
        }

        if (is_key_down('C') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            save_undo(img);
            shape(img, pos.x, pos.y, 'C');
        }

        if (is_key_down('T') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            save_undo(img);
            shape(img, pos.x, pos.y, 'T');
        }

        if (is_key_down('A') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();

            if (pos.x >= 0 && pos.x < img.W &&
                pos.y >= 0 && pos.y < img.H) {

                if (firstArcClick == true) {
                    arcX = pos.x;
                    arcY = pos.y;
                    firstArcClick = false;
                }
                else {
                    int dx = pos.x - arcX;
                    int dy = pos.y - arcY;

                    save_undo(img);
                    arc(img, arcX, arcY, dx, dy, 255, 255, 255);

                    firstArcClick = true;
                }
            }
        }

        if (is_key_pressed('H')) {
            save_undo(img);
            Hmirror(img);
        }

        if (is_key_pressed('V')) {
            save_undo(img);
            Vmirror(img);
        }

        if (is_key_pressed('F')) {
            save_undo(img);
            frame(img, 5, 255, 255, 255);
        }

        if (is_key_pressed('L')) {
            save_undo(img);
            load_image(img, "Image.png");
        }

        if (is_key_pressed('I')) {
            save_undo(img);
            tint(img, 100, 100, 255);
        }

        if (is_key_down('K') && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();

            if (pos.x >= 0 && pos.x < img.W &&
                pos.y >= 0 && pos.y < img.H) {

                if (firstCropClick == true) {
                    cropX1 = pos.x;
                    cropY1 = pos.y;
                    firstCropClick = false;
                    cout << "First crop corner selected. Click the opposite corner.\n";
                }
                else {
                    int left = cropX1;
                    int top = cropY1;
                    int right = pos.x;
                    int bottom = pos.y;

                    if (right < left) {
                        int temp = left;
                        left = right;
                        right = temp;
                    }

                    if (bottom < top) {
                        int temp = top;
                        top = bottom;
                        bottom = temp;
                    }
                    save_undo(img);
                    crop(img, left, top,
                        right - left + 1,
                        bottom - top + 1);

                    firstCropClick = true;
                    cout << "Crop complete.\n";
                }
            }
        }

        if (is_key_pressed('Y')) {
            save_undo(img);
            stretch(img, img.W + 50, img.H);
        }

        if (is_key_pressed('U')) {
            save_undo(img);
            stretch(img, img.W, img.H+30);
        }

        if (is_key_pressed('6')) {
            save_undo(img);
            compress(img, 50, 0);
        }

        if (is_key_pressed('7')) {
            save_undo(img);
            compress(img, 0, 30);
        }

        if (is_key_pressed('1')) {
            save_undo(img);
            leftBorder(img, 10, 0, 0, 0);
        }

        if (is_key_pressed('2')) {
            save_undo(img);
            rightBorder(img, 10, 0, 0, 0);
        }

        if (is_key_pressed('3')) {
            save_undo(img);
            topBorder(img, 10, 0, 0, 0);
        }

        if (is_key_pressed('4')) {
            save_undo(img);
            bottomBorder(img, 10, 0, 0, 0);
        }

        if (is_key_pressed('8')) {
            save_undo(img);
            scale(img, 90);
        }

        if (is_key_pressed('9')) {
            save_undo(img);
            scale(img, 110);
        }

        if (is_key_pressed('P')) {
            cout << "Type text and press Enter: ";
            cin.getline(message, 100);
        }

        if (message[0] != '\0' && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            save_undo(img);
            text(img, pos.x, pos.y, message, 20, 0, 0, 0);
            message[0] = '\0';
            textPlaced = true;
        }

        if (is_key_pressed('N')) {
            numberToDraw = read_number();
            numberReady = true;
        }

        if (numberReady && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            save_undo(img);
            text(img, pos.x, pos.y, TextFormat("%d", numberToDraw), 20, 0, 0, 0);
            textPlaced = true;
            numberReady = false;
        }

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
        if (is_mouse_left_pressed() && message[0] == '\0' && !numberReady &&  !is_key_down('A') && !is_key_down('K') && !is_key_down('R') && !is_key_down('C') && !is_key_down('T')) {
            save_undo(img);
        }
        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down() && !textPlaced && !is_key_down('A') && !is_key_down('K') && !is_key_down('R') && !is_key_down('C') && !is_key_down('T')) {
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
        if (textPlaced && !is_mouse_left_down()) {
            textPlaced = false;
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