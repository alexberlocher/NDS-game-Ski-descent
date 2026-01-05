/**
 * @file obstacle.c
 * @brief Obstacle implementation for Ski Descent
 *
 * Implements obstacle spawning, movement, and collision detection.
 */

#include "obstacle.h"
#include "player.h"
#include <stdlib.h>  // For rand()

// Helper: Check if two boxes overlap (AABB collision)
static bool boxesOverlap(int x1, int y1, int w1, int h1,
                          int x2, int y2, int w2, int h2) {
    return (x1 < x2 + w2 &&
            x1 + w1 > x2 &&
            y1 < y2 + h2 &&
            y1 + h1 > y2);
}

void obstacle_initManager(ObstacleManager* manager) {
    manager->scrollSpeed = 2;

    // Clear all obstacle slots
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        manager->obstacles[i].type = OBSTACLE_NONE;
        manager->obstacles[i].active = false;
        manager->obstacles[i].x = 0;
        manager->obstacles[i].y = 0;
        manager->obstacles[i].width = OBSTACLE_WIDTH;
        manager->obstacles[i].height = OBSTACLE_HEIGHT;
    }
}

bool obstacle_spawn(ObstacleManager* manager) {
    // Find an empty slot
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (!manager->obstacles[i].active) {
            Obstacle* obs = &manager->obstacles[i];

            // Random X position (within screen bounds)
            obs->x = rand() % (SCREEN_WIDTH - OBSTACLE_WIDTH);

            // Spawn above screen (will scroll into view)
            obs->y = -OBSTACLE_HEIGHT;

            // Random type (tree, rock, or snowman)
            int randType = rand() % 3;
            if (randType == 0) {
                obs->type = OBSTACLE_TREE;
            } else if (randType == 1) {
                obs->type = OBSTACLE_ROCK;
            } else {
                obs->type = OBSTACLE_SNOWMAN;
            }

            obs->width = OBSTACLE_WIDTH;
            obs->height = OBSTACLE_HEIGHT;
            obs->active = true;

            return true;
        }
    }

    // No free slot
    return false;
}

void obstacle_updateAll(ObstacleManager* manager) {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        Obstacle* obs = &manager->obstacles[i];

        if (obs->active) {
            // Move obstacle down (simulates player moving down slope)
            obs->y += manager->scrollSpeed;

            // Remove if off screen (below bottom)
            if (obs->y > SCREEN_HEIGHT) {
                obs->active = false;
                obs->type = OBSTACLE_NONE;
            }
        }
    }
}

ObstacleType obstacle_checkCollision(ObstacleManager* manager, Player* player) {
    CollisionBox playerBox;
    player_getCollisionBox(player, &playerBox);

    for (int i = 0; i < MAX_OBSTACLES; i++) {
        Obstacle* obs = &manager->obstacles[i];

        if (obs->active) {
            if (boxesOverlap(playerBox.x, playerBox.y,
                             playerBox.width, playerBox.height,
                             obs->x, obs->y,
                             obs->width, obs->height)) {
                return obs->type;  // Return the type of obstacle hit
            }
        }
    }

    return OBSTACLE_NONE;  // No collision
}

void obstacle_clearAll(ObstacleManager* manager) {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        manager->obstacles[i].active = false;
        manager->obstacles[i].type = OBSTACLE_NONE;
    }
}

void obstacle_setSpeed(ObstacleManager* manager, int speed) {
    manager->scrollSpeed = speed;
}
