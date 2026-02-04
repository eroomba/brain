#ifndef BRUI_H
#define BRUI_H

#include "include/raylib.h"

#define MAX_CANVAS_SIZE 1000

typedef struct BPixel {
    Rectangle draw;
    Rectangle hit;
    bool is_on;
} BPixel;

typedef struct BButton {
    Rectangle draw;
    Rectangle hit;
    bool is_on;
    Color foreground;
    Color background;
    Color foreground_on;
    Color background_on;
    int cornerRaduis;
} BButton;

typedef struct BCanvas {
    int x;
    int y;
    int rows;
    int cols;
    int pixel_size;
    Rectangle hit;
    BPixel* pixels[MAX_CANVAS_SIZE];
} BCanvas;

BCanvas* create_canvas(int x, int y, int rows, int cols, int pixel_size);
void hit_canvas(BCanvas* canvas, Vector2 click);
void free_canvas(BCanvas* canvas);
void draw_button(BButton* button);
void draw_pixel(BPixel* pix);
void draw_canvas(BCanvas* canvas);

#endif