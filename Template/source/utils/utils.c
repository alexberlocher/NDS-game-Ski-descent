/**
 * @file utils.c
 * @brief Utility functions implementation for Ski Descent
 *
 * Implements common helper functions for random numbers and collision.
 */

#include "utils.h"
#include <stdlib.h>

int random_range(int min, int max) {
    if (min >= max) return min;
    return min + (rand() % (max - min + 1));
}

bool collision_check(int x1, int y1, int w1, int h1,
                     int x2, int y2, int w2, int h2) {
    return (x1 < x2 + w2 &&
            x1 + w1 > x2 &&
            y1 < y2 + h2 &&
            y1 + h1 > y2);
}
