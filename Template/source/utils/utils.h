/**
 * @file utils.h
 * @brief Utility functions for Ski Descent
 *
 * Common helper functions used across the project.
 */

#ifndef UTILS_H
#define UTILS_H

#include <nds.h>
#include <stdbool.h>

/**
 * @brief Generate random integer in range [min, max]
 * @param min Minimum value (inclusive)
 * @param max Maximum value (inclusive)
 * @return Random integer in specified range
 */
int random_range(int min, int max);

/**
 * @brief AABB collision detection between two rectangles
 * @param x1, y1, w1, h1 First rectangle (position and size)
 * @param x2, y2, w2, h2 Second rectangle (position and size)
 * @return true if rectangles overlap
 */
bool collision_check(int x1, int y1, int w1, int h1,
                     int x2, int y2, int w2, int h2);

#endif // UTILS_H
