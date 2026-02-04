#ifndef BRAIN_H
#define BRAIN_H

#include <float.h>

#define MAX_NEURONS 300
#define MAX_CONNECTIONS 64
#define INPUT_COUNT 48
#define OUTPUT_COUNT 10
#define NEURON_THRESHOLD 1.0f
#define NEURON_TIC 0.01f
#define NEURON_SET 1.0f
#define NEURON_PULSE 0.5f
#define NEURON_DRAIN 0.001f

typedef struct Neuron {
    int id;
    int idx;
    float charge;
    float timer;
    int display_x;
    int display_y;
    int synapse_count;
} Neuron;

typedef struct Brain {
    Neuron* neurons[MAX_NEURONS];
    float synapses[MAX_NEURONS][MAX_NEURONS];
    int size;
} Brain;

typedef struct Action {
    int step_num;
    float inputs[INPUT_COUNT];
} Action;

typedef struct BrainWidget {
    float rotation;
    float size;
    int color;
    int display_x;
    int display_y;
} BrainWidget;

typedef struct BrainWidget2 {
    float size;
    float h_size;
    float v_size;
    int display_x;
    int display_y;
    Color color;
} BrainWidget2;

Brain* new_brain(int size);
void free_brain(Brain* brain);
void connect_brain(Brain* brain);
void print_brain_synapses(Brain* brain);
void print_brain_outputs(Brain* brain);
void apply_charge(Brain* brain, int idx, float charge);
void run_brain(Brain* brain);

#endif