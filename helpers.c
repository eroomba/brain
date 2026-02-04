#include <stdlib.h>
#include "helpers.h"

void shuffle_int_array(int* array, int size) {
    if (size > 1) {
        int i = 0;
        for (i = 0; i < size; i++) {
            int r = rand() % size; 
            float tmp = array[i];
            array[i] = array[r];
            array[r] = tmp;
        }
    }
}