// Roll number: BSCS26014
#include "picture.h"
#include <math.h>
#include "raylib.h"
#include <iostream>
using namespace std;

Picture tempImg;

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
void circle(Picture& img, int centerX, int centerY, int radius, unsigned char r, unsigned char g, unsigned char b) {

    if (radius < 0) {
        return;
    }

    int innerRadius = radius - 1;
    if (innerRadius < 0) {
        innerRadius = 0;
    }

    int y = -radius;

    while (y <= radius) {
        int x = -radius;

        while (x <= radius) {

            int distance = x * x + y * y;

            if (distance <= radius * radius && distance >= innerRadius * innerRadius) {

                int px = centerX + x;
                int py = centerY + y;

                if (px >= 0 && px < img.W && py >= 0 && py < img.H) {

                    img.pic[py][px][0] = r;
                    img.pic[py][px][1] = g;
                    img.pic[py][px][2] = b;
                }
            }

            x++;
        }
        y++;
    }
}
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b) {

    line(img, x1, y1, x2, y2, r, g, b);
    line(img, x2, y2, x3, y3, r, g, b);
    line(img, x3, y3, x1, y1, r, g, b);
}
void shape(Picture& img, int x, int y, char type,int size) {
    if (type == 'R') {
        int height = size / 2;
        rectangle(img, x - size, y - height, x + size, y + height, 255, 255, 255);
    }

    if (type == 'C') {
        circle(img, x, y, size, 255, 255, 255);
    }

    if (type == 'T') {
        triangle(img, x, y - size, x - size, y + size, x + size, y + size, 255, 255, 255);
    }
}
void red(Picture& img) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;

            x++;
        }
        y++;
    }
}
void arc(Picture& img, int centerX, int centerY, int dx, int dy, unsigned char r, unsigned char g, unsigned char b) {

    int radius = round(sqrt(dx * dx + dy * dy));

    int y = -radius;
    
    while (y <= radius) {
        int x = -radius;

        while (x <= radius) {
            int distance = x * x + y * y;
            int direction = x * dx + y * dy;

            if (radius > 0 && distance <= radius * radius && distance >= (radius - 1) * (radius - 1) && direction <= 0) {

                line(img, centerX + x, centerY + y, centerX + x, centerY + y, r, g, b);
            }

            x++;
        }
        y++;
    }
}
void Hmirror(Picture& img) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W / 2) {
            int c = 0;

            while (c < 3) {
                unsigned char temp = img.pic[y][x][c];

                img.pic[y][x][c] = img.pic[y][img.W - 1 - x][c];

                img.pic[y][img.W - 1 - x][c] = temp;

                c++;
            }
            x++;
        }
        y++;
    }
}
void Vmirror(Picture& img) {
    int y = 0;

    while (y < img.H / 2) {
        int x = 0;

        while (x < img.W) {
            int c = 0;

            while (c < 3) {
                unsigned char temp = img.pic[y][x][c];

                img.pic[y][x][c] = img.pic[img.H - 1 - y][x][c];

                img.pic[img.H - 1 - y][x][c] = temp;

                c++;
            }
            x++;
        }
        y++;
    }
}
void leftBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W && x < thickness) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}
void rightBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            if (x >= img.W - thickness) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}
void topBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b) {
    int y = 0;

    while (y < img.H && y < thickness) {
        int x = 0;

        while (x < img.W) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}
void bottomBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            if (y >= img.H - thickness) {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}
void frame(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b) {

    if (thickness <= 0) {
        return;
    }

    int i = 0;

    while (i < thickness) {
        int x1 = i;
        int y1 = i;
        int x2 = img.W - 1 - i;
        int y2 = img.H - 1 - i;

        if (x1 > x2 || y1 > y2) {
            break;
        }

        rectangle(img, x1, y1, x2, y2, r, g, b);
        i++;
    }
}
void crop(Picture& img, int x, int y, int width, int height) {
    if (x < 0 || y < 0) return;
    if (width <= 0 || height <= 0) return;
    if (x + width > img.W) return;
    if (y + height > img.H) return;

    int row = 0;

    while (row < height) {
        int col = 0;

        while (col < width) {
            img.pic[row][col][0] = img.pic[y + row][x + col][0];
            img.pic[row][col][1] = img.pic[y + row][x + col][1];
            img.pic[row][col][2] = img.pic[y + row][x + col][2];

            col++;
        }

        row++;
    }

    img.W = width;
    img.H = height;
}
void tint(Picture& img, unsigned char r, unsigned char g, unsigned char b) {

    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            img.pic[y][x][0] = (img.pic[y][x][0] + r) / 2;
            img.pic[y][x][1] = (img.pic[y][x][1] + g) / 2;
            img.pic[y][x][2] = (img.pic[y][x][2] + b) / 2;

            x++;
        }

        y++;
    }
}
void stretch(Picture& img, int newWidth, int newHeight) {
    if (newWidth <= 0 || newWidth > 1000 || newHeight <= 0 || newHeight > 1000) {
        return;
    }

    int oldWidth = img.W;
    int oldHeight = img.H;

    int y = 0;

    while (y < newHeight) {
        int x = 0;

        while (x < newWidth) {
            int oldX = x * oldWidth / newWidth;
            int oldY = y * oldHeight / newHeight;

            tempImg.pic[y][x][0] = img.pic[oldY][oldX][0];
            tempImg.pic[y][x][1] = img.pic[oldY][oldX][1];
            tempImg.pic[y][x][2] = img.pic[oldY][oldX][2];

            x++;
        }
        y++;
    }

    y = 0;

    while (y < newHeight) {
        int x = 0;

        while (x < newWidth) {
            img.pic[y][x][0] = tempImg.pic[y][x][0];
            img.pic[y][x][1] = tempImg.pic[y][x][1];
            img.pic[y][x][2] = tempImg.pic[y][x][2];

            x++;
        }
        y++;
    }

    img.W = newWidth;
    img.H = newHeight;
}
void compress(Picture& img, int amountW, int amountH) {
    int newWidth = img.W - amountW;
    int newHeight = img.H - amountH;

    if (newWidth > 0 && newHeight > 0) {
        stretch(img, newWidth, newHeight);
    }
}
void scale(Picture& img, int percent) {
    if (percent <= 0) {
        return;
    }

    int newWidth = img.W * percent / 100;
    int newHeight = img.H * percent / 100;

    stretch(img, newWidth, newHeight);
}
void text(Picture& img, int x, int y, const char message[], int size, unsigned char r, unsigned char g, unsigned char b) {
    Image tempImage = GenImageColor(img.W, img.H, BLACK);
    Color* pixels = (Color*)tempImage.data;

    int py = 0;
    while (py < img.H) {
        int px = 0;
        while (px < img.W) {
            int index = py * img.W + px;

            pixels[index] = Color{
                img.pic[py][px][0],
                img.pic[py][px][1],
                img.pic[py][px][2],
                255
            };

            px++;
        }
        py++;
    }

    ImageDrawText(&tempImage, message, x, y, size, Color{ r, g, b, 255 });

    py = 0;
    while (py < img.H) {
        int px = 0;
        while (px < img.W) {
            int index = py * img.W + px;

            img.pic[py][px][0] = pixels[index].r;
            img.pic[py][px][1] = pixels[index].g;
            img.pic[py][px][2] = pixels[index].b;

            px++;
        }
        py++;
    }

    UnloadImage(tempImage);
}
int read_number() {
    int number;

    cout << "Type a number and press Enter: ";
    cin >> number;
    cin.ignore();

    return number;
}
void load_image(Picture& img, const char fileName[]) {
    Image source = LoadImage(fileName);

    if (source.data==0) {
        return;
    }

    ImageResize(&source, img.W, img.H);

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            Color pixel = GetImageColor(source, x, y);

            img.pic[y][x][0] = pixel.r;
            img.pic[y][x][1] = pixel.g;
            img.pic[y][x][2] = pixel.b;

            x++;
        }
        y++;
    }

    UnloadImage(source);
}

Picture undoPicture;
Picture redoPicture;
bool hasUndo = false;
bool hasRedo = false;

void save_undo(Picture& img) {
    undoPicture = img;
    hasUndo = true;
    hasRedo = false;
}

void undo(Picture& img) {
    if (hasUndo) {
        redoPicture = img;
        img = undoPicture;
        hasUndo = false;
        hasRedo = true;
    }
}

void redo(Picture& img) {
    if (hasRedo) {
        undoPicture = img;
        img = redoPicture;
        hasUndo = true;
        hasRedo = false;
    }
}