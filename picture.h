//BSCS26014
#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/
void line(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b);
void grey(Picture& img);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, unsigned char r, unsigned char g, unsigned char b);
void circle(Picture& img, int centerX, int centerY, int radius, unsigned char r, unsigned char g, unsigned char b);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, unsigned char r, unsigned char g, unsigned char b);
void red(Picture& img);
void arc(Picture& img, int centerX, int centerY, int dx, int dy, unsigned char r, unsigned char g, unsigned char b);
void Hmirror(Picture& img);
void Vmirror(Picture& img);
void leftBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b);
void rightBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b);
void topBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b);
void bottomBorder(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b);
void frame(Picture& img, int thickness, unsigned char r, unsigned char g, unsigned char b);
void crop(Picture& img, int x, int y, int width, int height);
void tint(Picture& img, unsigned char r, unsigned char g, unsigned char b);
void stretch(Picture& img, int newWidth, int newHeight);
void compress(Picture& img, int amountW, int amountH);
void scale(Picture& img, int percent);
void text(Picture& img, int x, int y, const char message[], int size, unsigned char r, unsigned char g, unsigned char b);
int read_number();
void shape(Picture& img, int x, int y, char type, int size);
void load_image(Picture& img, const char fileName[]);
void save_undo(Picture& img);
void undo(Picture& img);
void redo(Picture& img);

#endif // PICTURE_H