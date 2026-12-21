// Roll number: BSCS26014
#include "picture.h"

void line(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {

    int dx = x2 - x1;
    if (dx < 0) {
        dx = -dx;
    }

    int dy = y2 - y1;
    if (dy < 0) {
        dy = -dy;
    }
    dy = -dy;

    int sx = -1;
    if (x1 < x2) {
        sx = 1;
    }

    int sy = -1;
    if (y1 < y2) {
        sy = 1;
    }

    int err = dx + dy;

    while (true) {
        if (x1 >= 0 && x1 < img.W && y1 >= 0 && y1 < img.H) {

            img.pic[y1][x1][0] = r;
            img.pic[y1][x1][1] = g;
            img.pic[y1][x1][2] = b;
        }

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;

        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }

        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}
void grey(Picture& img) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            int average = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;

            img.pic[y][x][0] = average;
            img.pic[y][x][1] = average;
            img.pic[y][x][2] = average;

            x++;
        }
        y++;
    }
}
void rectangle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b) {

    line(img, x1, y1, x2, y1, r, g, b); // Top
    line(img, x2, y1, x2, y2, r, g, b); // Right
    line(img, x2, y2, x1, y2, r, g, b); // Bottom
    line(img, x1, y2, x1, y1, r, g, b); // Left
}