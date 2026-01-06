/**
 * @file graphics_main.h
 * @brief Main engine graphics for Ski Descent (Top Screen)
 * 
 * Handles the gameplay screen: scrolling background, HUD, sprites.
 * Uses BG0 for HUD (tiled) and BG1 for slope (rotoscale/tiled).
 */

#ifndef GRAPHICS_MAIN_H
#define GRAPHICS_MAIN_H

#include <nds.h>
#include "../game/player.h"
#include "../game/obstacle.h"

/**
 * @brief Background layer IDs for Main Engine
 * 
 * These are returned by bgInit() and used for scrolling/updating.
 */
extern int bg0_hud;    // HUD layer (score display)
extern int bg1_slope;  // Slope layer (scrolling background)

/**
 * @brief Initialize the Main Engine (Top Screen)
 */
void graphics_main_init(void);

/**
 * @brief Scroll the slope background
 * @param scrollY Vertical scroll amount in pixels
 * 
 * Call this each frame with increasing scrollY to simulate skiing down.
 */
void graphics_main_scroll(int scrollY);

/**
 * @brief Update the HUD display
 * @param score Current player score
 * @param distance Distance traveled
 * @param highScore Best score achieved
 * Updates the score/distance/highScore display on the HUD layer.
 */
void graphics_main_updateHUD(int score, int distance, int highScore);

/**
 * @brief Clear the main screen (for transitions)
 */
void graphics_main_clear(void);

/**
 * @brief Draw player and obstacles as text characters (temporary)
 * Uses dirty-rect approach to prevent flickering.
 */
void graphics_main_drawGame(Player* player, ObstacleManager* obstacles);

/**
 * @brief Reset draw state (call when restarting game)
 * Clears previous position tracking and game area.
 */
void graphics_main_resetDrawState(void);

#endif
