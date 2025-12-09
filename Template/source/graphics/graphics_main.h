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
 * Updates the score/distance display on the HUD layer.
 */
void graphics_main_updateHUD(int score, int distance);

/**
 * @brief Clear the main screen (for transitions)
 */
void graphics_main_clear(void);

#endif
