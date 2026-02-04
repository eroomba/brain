#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "raylib.h"
#include "helpers.h"
#include "brain.h"
#include "brui.h"

int brain_size = 256;
bool draw_brain = false;
bool is_training = false;

int main() {

    srand(time(NULL));

    Brain* brain = new_brain(brain_size);
    connect_brain(brain);

    double dsp_sr = sqrt((double)brain_size);
    int dsp_h = INPUT_COUNT;
    if (OUTPUT_COUNT > INPUT_COUNT) {
        dsp_h = OUTPUT_COUNT;
    }
    int dsp_w = (int)floor((float)brain_size / (float)dsp_h);

    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Brain");
    SetTargetFPS(60);

    int frame = 0;
    int secs = 0;

    int mid_x = (int)((float)screenWidth * 0.5);
    int mid_y = (int)((float)screenHeight * 0.5);

    BCanvas* in_canvas = create_canvas(100, mid_y - 100, 8, 6, 25);

    float mouth_size_default = 2;
    float mouth_h_size_default = 40;
    float mouth_v_size_default = 40;

    BrainWidget2 mouth;
    mouth.display_x = screenWidth - 200;
    mouth.display_y = mid_y;
    mouth.size = mouth_size_default;
    mouth.h_size = mouth_h_size_default;
    mouth.v_size = mouth_v_size_default;
    mouth.color = PINK;


    BButton train_button;
    train_button.is_on = false;
    train_button.background = DARKGRAY;
    train_button.foreground = WHITE;
    train_button.background_on = GREEN;
    train_button.foreground_on = WHITE;
    train_button.cornerRaduis = 10;
    train_button.draw = (Rectangle){100, mid_y + 120, 150, 50 };
    train_button.hit = (Rectangle){100, mid_y + 120, 150, 50 };


    int out_i = brain->size - OUTPUT_COUNT;

    while (!WindowShouldClose()) {

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mp = GetMousePosition();
            hit_canvas(in_canvas, mp);
            if (CheckCollisionPointRec(mp, train_button.hit)) {
                train_button.is_on = !train_button.is_on;
            }
        }

        if (train_button.is_on) {
            int p;
            for (p = 0; p < in_canvas->rows * in_canvas->cols; p++) {
                if (in_canvas->pixels[p]->is_on) {
                    apply_charge(brain, p, NEURON_PULSE);
                }
            }
        }

        run_brain(brain);


        mouth.size = (brain->neurons[out_i]->charge * mouth_size_default) + (brain->neurons[out_i + 1]->charge * mouth_size_default);

        if (mouth.size > 3) mouth.size = 3;
        else if (mouth.size < 0.5) mouth.size = 1;

        mouth.h_size = (brain->neurons[out_i + 2]->charge * mouth_h_size_default) + (brain->neurons[out_i + 3]->charge * mouth_h_size_default);

        if (mouth.h_size > 160) mouth.h_size = 160;
        else if (mouth.h_size < 20) mouth.h_size = 20;

        mouth.v_size = (brain->neurons[out_i + 4]->charge * mouth_v_size_default) + (brain->neurons[out_i + 5]->charge * mouth_v_size_default);

        if (mouth.v_size > 160) mouth.v_size = 160;
        else if (mouth.v_size < 20) mouth.v_size = 20;


        frame++;
        if (frame >= 60) {
            frame = 0;
            secs++;
        }
        char step_text[256];
        sprintf(step_text, "FRAME: %d : %d\0", secs, frame);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText(step_text, 20, 20, 20, DARKGRAY);

        draw_canvas(in_canvas);
        DrawEllipse(mouth.display_x, mouth.display_y, mouth.h_size * mouth.size, mouth.v_size * mouth.size, mouth.color);

        draw_button(&train_button);

        EndDrawing();
    }

    CloseWindow();

    free_canvas(in_canvas);
    free_brain(brain);

    return 0;
}