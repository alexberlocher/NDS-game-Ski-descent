/**
 * @file game.c
 * @brief Game state management implementation for Ski Descent
 * 
 * Implements game states (menu, playing, paused, game over)
 * and main game loop coordination.
 */

#include "game.h"
#include "../timers/timers.h"
#include "../audio/audio.h"
#include "../utils/storage.h"
#include "../graphics/graphics_main.h"

// Default scroll speed (pixels per frame)
#define DEFAULT_SCROLL_SPEED 2

/**
 * @brief Initialize the game structure with default values
 */
void game_init(Game* game) {
    game->state = STATE_MENU;
    game->score = 0;
    game->distance = 0;
    game->scrollSpeed = DEFAULT_SCROLL_SPEED;
    game->highScore = 0;  // Will be loaded from storage later

    // Initialize player
    player_init(&game->player);

    // Initialize obstacles
    obstacle_initManager(&game->obstacles);
}

/**
 * @brief Update game logic for one frame
 */
void game_update(Game* game) {
    // Only update if we're playing
    if (game->state != STATE_PLAYING) {
        return;
    }

    // Update distance based on scroll speed
    game->distance += game->scrollSpeed;

    // Update score (1 point per 10 pixels traveled)
    game->score = game->distance / 10;

    // Sync obstacle speed with game scroll speed
    obstacle_setSpeed(&game->obstacles, game->scrollSpeed);

    // Update all obstacles (move them down)
    obstacle_updateAll(&game->obstacles);

    // Check for collision with player
    ObstacleType hitType = obstacle_checkCollision(&game->obstacles, &game->player);
    if (hitType != OBSTACLE_NONE) {
        // Play appropriate sound effect based on obstacle type
        if (hitType == OBSTACLE_ROCK) {
            audio_playSfxRock();
        } else {
            // Tree or Snowman
            audio_playSfxTreeSnowman();
        }
        game_setState(game, STATE_GAME_OVER);
    }
}

/**
 * @brief Change the game state
 */
void game_setState(Game* game, GameState newState) {
    GameState oldState = game->state;
    game->state = newState;

    // Handle state transitions
    if (newState == STATE_PLAYING) {
        if (oldState == STATE_MENU || oldState == STATE_GAME_OVER) {
            // Starting fresh - play music from beginning
            audio_playMusic();
        } else if (oldState == STATE_PAUSED) {
            // Resuming - restore volume
            audio_resumeMusic();
        }
    } else if (newState == STATE_PAUSED) {
        // Pause music (mute but keep playing)
        audio_pauseMusic();
    } else if (newState == STATE_GAME_OVER) {
        timers_stopSpawnTimer();
        // Don't stop music immediately - let SFX play
        // Music will be restarted on next game

        if (game->score > game->highScore) {
            game->highScore = game->score;
        }
    }
}

/**
 * @brief Reset game to initial playing state (for restart)
 */
void game_reset(Game* game) {
    game->score = 0;
    game->distance = 0;
    game->scrollSpeed = DEFAULT_SCROLL_SPEED;

    // Reset player position
    player_reset(&game->player);

    // Clear all obstacles
    obstacle_clearAll(&game->obstacles);

    // Reset graphics draw state (clear previous positions)
    graphics_main_resetDrawState();

    // Use game_setState to properly start music
    game_setState(game, STATE_PLAYING);
}
