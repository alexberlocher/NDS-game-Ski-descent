/**
 * @file player.h
 * @brief Player (skier) definitions for Ski Descent
 *
 * Defines player struct and movement functions.
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <nds.h>
#include <stdbool.h>

// Screen boundaries
#define SCREEN_WIDTH  256
#define SCREEN_HEIGHT 192

// Player constants
#define PLAYER_WIDTH  16    // Skier sprite width
#define PLAYER_HEIGHT 16    // Skier sprite height
#define PLAYER_SPEED  3     // Pixels per frame when moving
#define PLAYER_START_X ((SCREEN_WIDTH - PLAYER_WIDTH) / 2)   // Center X
#define PLAYER_START_Y (SCREEN_HEIGHT - PLAYER_HEIGHT - 20)  // Near bottom

/**
 * @brief Collision box for collision detection
 */
typedef struct {
    int x, y;           // Top-left corner
    int width, height;  // Size
} CollisionBox;

/**
 * @brief Player (skier) data structure
 */
typedef struct Player {
    int x, y;           // Position (top-left of sprite)
    int width, height;  // Size
    int speed;          // Movement speed
    bool active;        // Is player active?
} Player;

/**
 * @brief Initialize player with default values
 * @param player Pointer to Player structure
 */
void player_init(Player* player);

/**
 * @brief Move player left
 * @param player Pointer to Player structure
 */
void player_moveLeft(Player* player);

/**
 * @brief Move player right
 * @param player Pointer to Player structure
 */
void player_moveRight(Player* player);

/**
 * @brief Get player's collision box
 * @param player Pointer to Player structure
 * @param box Pointer to CollisionBox to fill
 */
void player_getCollisionBox(Player* player, CollisionBox* box);

/**
 * @brief Reset player to starting position
 * @param player Pointer to Player structure
 */
void player_reset(Player* player);

#endif // PLAYER_H
