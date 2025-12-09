/**
 * @file input.h
 * @brief Input handling for Ski Descent
 * 
 * Handles keypad polling, key interrupts (IRQ), and touchscreen input.
 */

#ifndef INPUT_H
#define INPUT_H

#include <nds.h>
#include "../game/game.h"
#include "../graphics/graphic_sub.h"

/**
 * @brief Initialize input system
 * 
 * Sets up any required interrupts for keypad.
 * Call once at startup.
 */
void input_init(void);

/**
 * @brief Update input and process actions
 * @param game Pointer to game state
 * 
 * Call every frame after scanKeys().
 * Handles touchscreen zones and keypad input.
 */
void input_update(Game* game);

/**
 * @brief Check if a touch is within a zone
 * @param touch Current touch position
 * @param zone Zone to check against
 * @return true if touch is inside zone
 */
bool input_touchInZone(touchPosition* touch, TouchZone* zone);

/**
 * @brief Get current touch position
 * @param touch Pointer to store touch position
 * @return true if screen is being touched
 */
bool input_getTouch(touchPosition* touch);

#endif // INPUT_H
