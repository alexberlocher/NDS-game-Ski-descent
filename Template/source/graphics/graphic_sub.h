/**
 * @file graphic_sub.h
 * @brief Sub engine graphics for Ski Descent (Bottom Screen)
 *
 * Handles the menu/control dashboard screen.
 * Uses BG0 for menu UI (tiled) and OAM sprites for buttons.
 */

#ifndef GRAPHIC_SUB_H
#define GRAPHIC_SUB_H

#include <nds.h>
#include "../game/game.h"

// Button IDs (returned by graphics_sub_getTouchedButton)
#define BTN_ID_PLAY      0
#define BTN_ID_PAUSE     1
#define BTN_ID_SPEED_UP  2
#define BTN_ID_SPEED_DOWN 3

/**
 * @brief Touch button zone definition
 *
 * Defines a rectangular touch area on the bottom screen.
 */
typedef struct {
    int x1, y1;  // Top-left corner
    int x2, y2;  // Bottom-right corner
} TouchZone;

// Touch zones for menu buttons
extern TouchZone zone_play;      // PLAY/RESUME button
extern TouchZone zone_pause;     // PAUSE button
extern TouchZone zone_speedUp;   // SPEED UP button
extern TouchZone zone_speedDown; // SPEED DOWN button

/**
 * @brief Initialize the Sub Engine (Bottom Screen)
 *
 * Sets up video mode, VRAM, backgrounds, and button sprites.
 */
void graphics_sub_init(void);

/**
 * @brief Draw the menu screen
 * @param state Current game state
 *
 * Draws appropriate menu based on game state (main menu, pause, game over).
 * Also updates which button sprites are visible.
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
 * @brief Update the high score display on menu
 * @param highScore Current high score value
 */
void graphics_sub_updateHighScore(int highScore);

/**
 * @brief Clear the sub screen
 */
void graphics_sub_clear(void);

/**
 * @brief Check which button was touched
 * @param touch Touch position from touchRead()
 * @return Button ID (BTN_ID_*) or -1 if no button touched
 */
int graphics_sub_getTouchedButton(touchPosition* touch);

#endif // GRAPHIC_SUB_H
