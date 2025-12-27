/**
 * @file game.h
 * @brief Game state management for Ski Descent
 * 
 * Handles game states (menu, playing, paused, game over)
 * and main game loop coordination.
 */

#ifndef GAME_H
#define GAME_H

#include <nds.h>
#include "player.h"
#include "obstacle.h"

/**
 * @brief Game state enumeration
 * 
 * Defines all possible states the game can be in.
 * The game transitions between these states based on player input and events.
 */
typedef enum {
    STATE_MENU,      // Main menu - waiting to start
    STATE_PLAYING,   // Active gameplay
    STATE_PAUSED,    // Game paused
    STATE_GAME_OVER  // Player hit obstacle - game ended
} GameState;

/**
 * @brief Main game data structure
 * 
 * Holds all game-related data including state, score, and settings.
 */
typedef struct Game {
    GameState state;           // Current game state
    int score;                 // Current score (based on distance)
    int distance;              // Distance traveled in pixels
    int scrollSpeed;           // Current scroll speed (pixels per frame)
    int highScore;             // Best score (loaded from storage)
    Player player;             // The skier
    ObstacleManager obstacles; // Obstacle manager
} Game;

/**
 * @brief Initialize the game structure with default values
 * @param game Pointer to Game structure to initialize
 */
void game_init(Game* game);

/**
 * @brief Update game logic for one frame
 * @param game Pointer to Game structure
 */
void game_update(Game* game);

/**
 * @brief Change the game state
 * @param game Pointer to Game structure
 * @param newState The new state to transition to
 */
void game_setState(Game* game, GameState newState);

/**
 * @brief Reset game to initial playing state (for restart)
 * @param game Pointer to Game structure
 */
void game_reset(Game* game);

#endif 
