#include <stdlib.h>
#include "include/raylib.h"
#include "brui.h"

BCanvas* create_canvas(int x, int y, int rows, int cols, int pixel_size) {
    BCanvas* canvas = malloc(sizeof(BCanvas));

    canvas->x = x;
    canvas->y = y;
    canvas->rows = rows;
    canvas->cols = cols;
    canvas->pixel_size = pixel_size;
    int c_x = x;
    int c_y = y;
    int i, j;
    for (j = 0; j < rows; j++) {
        for (i = 0; i < cols; i++) {
            int pidx = (cols * j) + i;
            canvas->pixels[pidx] = malloc(sizeof(BPixel));
            canvas->pixels[pidx]->hit = (Rectangle){ c_x, c_y, pixel_size, pixel_size };
            canvas->pixels[pidx]->draw = (Rectangle){ c_x, c_y, pixel_size, pixel_size };
            canvas->pixels[pidx]->is_on = false;
            c_x += pixel_size;
        }
        c_y += pixel_size;
        c_x = x;
    }

    canvas->hit = (Rectangle){ canvas->x, canvas->y, cols * pixel_size, rows * pixel_size };

    return canvas;
}

void hit_canvas(BCanvas* canvas, Vector2 click) {
    if (CheckCollisionPointRec(click, canvas->hit)) {
        int i;
        for (i = 0; i < canvas->rows * canvas->cols; i++) {
            if (CheckCollisionPointRec(click, canvas->pixels[i]->hit)) {
                canvas->pixels[i]->is_on = !canvas->pixels[i]->is_on;
                break;
            }
        }
    }
}

void free_canvas(BCanvas* canvas) {
    int i, j;
    for (i = 0; i < canvas->rows * canvas->cols; i++) {
        free(canvas->pixels[i]);
    }
    free(canvas);
}

void draw_button(BButton* button) {
    Color bbg = button->background;
    if (button->is_on) {
        bbg = button->background_on;
    }
    if (button->cornerRaduis > 0) {
        Rectangle dr = (Rectangle){ button->draw.x, button->draw.y + button->cornerRaduis, button->draw.width, button->draw.height - (2 * button->cornerRaduis) };
        DrawRectangleRec(dr, bbg);
        dr = (Rectangle){ button->draw.x + button->cornerRaduis, button->draw.y, button->draw.width - (2 * button->cornerRaduis), button->draw.height };
        DrawRectangleRec(dr, bbg);
        DrawCircle(button->draw.x + button->cornerRaduis, button->draw.y + button->cornerRaduis, button->cornerRaduis, bbg);
        DrawCircle(button->draw.x + button->draw.width - button->cornerRaduis, button->draw.y + button->cornerRaduis, button->cornerRaduis, bbg);
        DrawCircle(button->draw.x + button->cornerRaduis, button->draw.y + button->draw.height - button->cornerRaduis, button->cornerRaduis, bbg);
        DrawCircle(button->draw.x + button->draw.width - button->cornerRaduis, button->draw.y + button->draw.height - button->cornerRaduis, button->cornerRaduis, bbg);
    } else {
        DrawRectangleRec(button->draw, bbg);
    }
}

void draw_pixel(BPixel* pix) {
    if (pix->is_on) {
        DrawRectangleRec(pix->draw, BLACK);
    } else {
        DrawRectangleRec(pix->draw, WHITE);
    }
}

void draw_canvas(BCanvas* canvas) {
    int i, j;
    for (i = 0; i < canvas->rows * canvas->cols; i++) {
        draw_pixel(canvas->pixels[i]);
    }
    Rectangle dr = (Rectangle){ canvas->hit.x - 2, canvas->hit.y - 2, canvas->hit.width + 4, canvas->hit.height + 4 };
    DrawRectangleLinesEx(dr, 2, LIGHTGRAY);
}