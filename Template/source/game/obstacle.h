/**
 * @file obstacle.h
 * @brief Obstacle definitions for Ski Descent
 *
 * Defines obstacle types (trees, rocks) and spawning logic.
 */

#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <nds.h>
#include <stdbool.h>

// Forward declaration to avoid circular include
struct Player;
typedef struct Player Player;

// Maximum number of obstacles on screen at once
#define MAX_OBSTACLES 10

// Obstacle size (for collision)
#define OBSTACLE_WIDTH  16
#define OBSTACLE_HEIGHT 16

/**
 * @brief Types of obstacles
 */
typedef enum {
    OBSTACLE_NONE,     // Empty slot
    OBSTACLE_TREE,     // Tree obstacle
    OBSTACLE_ROCK,     // Rock obstacle
    OBSTACLE_SNOWMAN   // Snowman obstacle
} ObstacleType;

/**
 * @brief Single obstacle data
 */
typedef struct {
    ObstacleType type;  // Type of obstacle (or NONE if inactive)
    int x, y;           // Position
    int width, height;  // Size
    bool active;        // Is this obstacle active?
} Obstacle;

/**
 * @brief Obstacle manager - holds all obstacles
 */
typedef struct {
    Obstacle obstacles[MAX_OBSTACLES];
    int scrollSpeed;    // How fast obstacles move down
} ObstacleManager;

/**
 * @brief Initialize obstacle manager
 * @param manager Pointer to ObstacleManager
 */
void obstacle_initManager(ObstacleManager* manager);

/**
 * @brief Spawn a new obstacle at random X position
 * @param manager Pointer to ObstacleManager
 * @return true if spawned successfully, false if no free slot
 */
bool obstacle_spawn(ObstacleManager* manager);

/**
 * @brief Update all obstacles (move down, remove off-screen)
 * @param manager Pointer to ObstacleManager
 */
void obstacle_updateAll(ObstacleManager* manager);

/**
 * @brief Check collision between player and any obstacle
 * @param manager Pointer to ObstacleManager
 * @param player Pointer to Player
 * @return ObstacleType of collided obstacle (OBSTACLE_NONE if no collision)
 */
ObstacleType obstacle_checkCollision(ObstacleManager* manager, Player* player);

/**
 * @brief Clear all obstacles (for game reset)
 * @param manager Pointer to ObstacleManager
 */
void obstacle_clearAll(ObstacleManager* manager);

/**
 * @brief Set scroll speed for obstacles
 * @param manager Pointer to ObstacleManager
 * @param speed New scroll speed
 */
void obstacle_setSpeed(ObstacleManager* manager, int speed);

#endif // OBSTACLE_H
