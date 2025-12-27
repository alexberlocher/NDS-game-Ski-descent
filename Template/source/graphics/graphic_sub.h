/**
 * @file graphic_sub.h
 * @brief Sub engine graphics for Ski Descent (Bottom Screen)
 * 
 * Handles the menu/control dashboard screen.
 * Uses BG0 for menu UI (tiled).
 */

#ifndef GRAPHIC_SUB_H
#define GRAPHIC_SUB_H

#include <nds.h>
#include "../game/game.h"

/**
 * @brief Touch button zone definition
 * 
 * Defines a rectangular touch area on the bottom screen.
 */
typedef struct {
    int x1, y1;  // Top-left corner
    int x2, y2;  // Bottom-right corner
} TouchZone;

// Touch zones for menu buttons (defined in STRUCTURE.md)
extern TouchZone zone_start;     // START/PLAY/RESUME: x:88-168, y:60-100
extern TouchZone zone_pause;     // PAUSE: x:88-168, y:110-150
extern TouchZone zone_speedUp;   // SPEED UP: x:180-240, y:60-100
extern TouchZone zone_speedDown; // SPEED DOWN: x:180-240, y:110-150

/** Initialize the Sub Engine (Bottom Screen)
 * Sets up video mode, VRAM, and background for menu display.
 */
void graphics_sub_init(void);

/**
 * @brief Draw the menu screen
 * @param state Current game state
 * 
 * Draws appropriate menu based on game state (main menu, pause, game over).
 */
void graphics_sub_drawMenu(GameState state);

/**
 * @brief Highlight a button when touched
 * @param zone The touch zone that was pressed
 */
void graphics_sub_highlightButton(TouchZone* zone);

/**
 * @brief Update the speed indicator on menu
 * @param speed Current scroll speed value
 */
void graphics_sub_updateSpeed(int speed);

/**
 * @brief Clear the sub screen
 */
void graphics_sub_clear(void);

#endif // GRAPHIC_SUB_H
