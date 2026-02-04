#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "helpers.h"
#include "brain.h"

int id_seed = 0;

Brain* new_brain(int size) {
    Brain* brn = malloc(sizeof(Brain));
    int b_size = size;
    if (size < INPUT_COUNT) b_size = INPUT_COUNT;
    if (size < OUTPUT_COUNT) b_size = OUTPUT_COUNT;
    brn->size = b_size;

    int i, j;

    for (i = 0; i < MAX_NEURONS; i++) {
        for (j = 0; j < MAX_NEURONS; j++) {
            brn->synapses[i][j] = 0.0;
            brn->synapses[j][i] = 0.0;
        }
    }

    for (i = 0; i < b_size; i++) {
        Neuron* n = malloc(sizeof(Neuron));
        n->id = id_seed++;
        n->idx = i;
        n->charge = 0;
        n->timer = 0;
        n->synapse_count = 0;
        brn->neurons[i] = n;
    }

    return brn;
}

void free_brain(Brain* brain) {
    int i;
    for (i = 0; i < brain->size; i++) {
        free(brain->neurons[i]);
    }
    free(brain);
}

void connect_brain(Brain* brain) {
    int select[brain->size];
    int i, j, k, n;
    for (i = 0; i < brain->size; i++) {
        int select_size = brain->size;
        int start_i = 0;
        int end_i = brain->size;
        if (i < INPUT_COUNT) {
            start_i = INPUT_COUNT;
            select_size -= INPUT_COUNT;
        } else if (i > select_size - OUTPUT_COUNT) {
            select_size -= OUTPUT_COUNT;
            end_i = brain->size - OUTPUT_COUNT;
        }
        int k = 0;
        for (n = start_i; n < end_i; n++) {
            select[k] = n;
            k++;
        }

        int conn_count = MAX_CONNECTIONS - brain->neurons[i]->synapse_count;
        if (i < INPUT_COUNT || i > brain->size - OUTPUT_COUNT) {
            conn_count--;
        }
        shuffle_int_array(&select[0], select_size);
        int sel_idx = 0;
        for (j = 0; j < conn_count; j++) {
            int jidx = select[j];
            if (jidx != brain->neurons[i]->idx && brain->neurons[jidx]->synapse_count < MAX_CONNECTIONS) {
                brain->synapses[i][jidx] = 1.0;
                brain->synapses[jidx][i] = 1.0;
                brain->neurons[i]->synapse_count++;
                brain->neurons[jidx]->synapse_count++;
            }
        }
    }
}

void print_brain_synapses(Brain* brain) {
    int i, j;
    for (i = 0; i < brain->size; i++) {
        printf("[ ");
        for (j = 0; j < brain->size; j++) {
            if (brain->synapses[i][j] >= 0.0) printf(" ");
            printf("%.2f ", brain->synapses[i][j]);
        }
        printf("]\r\n");
    }
}

void print_brain_outputs(Brain* brain) {
    int i;
    printf("<< ");
    for (i = brain->size - OUTPUT_COUNT; i < brain->size; i++) {
        printf("%.2f ", brain->neurons[i]->charge);
    }
    printf(">>\r\n");
}

void apply_charge(Brain* brain, int idx, float charge) {
    if (idx < brain->size) {
        if (brain->neurons[idx]->charge + charge >= NEURON_THRESHOLD) {
            float p_charge = brain->neurons[idx]->charge;
            brain->neurons[idx]->charge = 0.0;
            int j;
            for (j = 0; j < brain->size; j++) {
                if (brain->synapses[idx][j] >= 0 && idx != j) {
                    if (brain->neurons[j]->charge + (NEURON_PULSE * brain->synapses[idx][j]) >= NEURON_THRESHOLD) {
                        brain->neurons[j]->charge = 0.0;
                        brain->synapses[idx][j] += 0.05f;
                        brain->synapses[j][idx] += 0.05f;
                    } else {
                        apply_charge(brain, j, NEURON_PULSE * brain->synapses[idx][j]);
                    }
                }
            }
        } else {
            brain->neurons[idx]->charge += charge;
            brain->neurons[idx]->timer = NEURON_SET;
        }
    }
}

void run_brain(Brain* brain) {
    int i;
    for (i = 0; i < brain->size; i++) {
        if (brain->neurons[i]->timer >= NEURON_TIC) {
            brain->neurons[i]->timer -= NEURON_TIC;
            if (brain->neurons[i]->charge > NEURON_DRAIN) {
                brain->neurons[i]->charge -= NEURON_DRAIN;
            } else {
                brain->neurons[i]->charge = 0;
            }
        } else if (brain->neurons[i]->charge > 0.0) {
            brain->neurons[i]->charge = 0.0;
            brain->neurons[i]->timer = 0.0;
        }
    }
}