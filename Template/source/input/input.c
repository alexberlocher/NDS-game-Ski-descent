/**
 * @file input.c
 * @brief Input handling implementation for Ski Descent
 * 
 * Implements keypad and touchscreen input processing.
 */

#include "input.h"
#include "../graphics/graphic_sub.h"

// Track if touch was already pressed (to detect new press vs hold)
static bool wasTouching = false;

/**
 * @brief Initialize input system
 */
void input_init(void) {
    // For now, we use polling
    // Key interrupts (IRQ) will be added in Week 2
    wasTouching = false;
}

/**
 * @brief Check if a touch is within a zone
 */
bool input_touchInZone(touchPosition* touch, TouchZone* zone) {
    return (touch->px >= zone->x1 && touch->px <= zone->x2 &&
            touch->py >= zone->y1 && touch->py <= zone->y2);
}

/**
 * @brief Get current touch position
 */
bool input_getTouch(touchPosition* touch) {
    if (keysHeld() & KEY_TOUCH) {
        touchRead(touch);
        return true;
    }
    return false;
}

/**
 * @brief Update input and process actions
 * 
 * Handles:
 * - Touchscreen: Start/Pause, Speed buttons
 * - Keypad: Left/Right for steering (in playing state)
 */
void input_update(Game* game) {
    touchPosition touch;
    bool isTouching = input_getTouch(&touch);
    
    // Detect NEW touch (not held from last frame)
    bool newTouch = isTouching && !wasTouching;
    wasTouching = isTouching;
    
    // Handle touch input based on game state
    if (newTouch) {
        switch (game->state) {
            case STATE_MENU:
                // Touch anywhere in start zone to begin
                if (input_touchInZone(&touch, &zone_start)) {
                    game_setState(game, STATE_PLAYING);
                    graphics_sub_drawMenu(game->state);
                }
                break;
                
            case STATE_PLAYING:
                // Touch to pause
                if (input_touchInZone(&touch, &zone_pause)) {
                    game_setState(game, STATE_PAUSED);
                    graphics_sub_drawMenu(game->state);
                }
                // Speed buttons
                else if (input_touchInZone(&touch, &zone_slow)) {
                    if (game->scrollSpeed > 1) {
                        game->scrollSpeed--;
                        graphics_sub_updateSpeed(game->scrollSpeed);
                    }
                }
                else if (input_touchInZone(&touch, &zone_fast)) {
                    if (game->scrollSpeed < 5) {
                        game->scrollSpeed++;
                        graphics_sub_updateSpeed(game->scrollSpeed);
                    }
                }
                break;
                
            case STATE_PAUSED:
                // Touch to resume
                if (input_touchInZone(&touch, &zone_pause)) {
                    game_setState(game, STATE_PLAYING);
                    graphics_sub_drawMenu(game->state);
                }
                break;
                
            case STATE_GAME_OVER:
                // Touch anywhere to restart
                game_reset(game);
                graphics_sub_drawMenu(game->state);
                break;
        }
    }
    
    // Handle keypad input (only when playing)
    // Left/Right steering will be implemented with player movement in Week 2
    if (game->state == STATE_PLAYING) {
        u32 keys = keysHeld();
        
        if (keys & KEY_LEFT) {
            // Move player left (to be implemented)
        }
        if (keys & KEY_RIGHT) {
            // Move player right (to be implemented)
        }
        
        // Start button can also pause (using keysDown for single press)
        if (keysDown() & KEY_START) {
            game_setState(game, STATE_PAUSED);
            graphics_sub_drawMenu(game->state);
        }
    }
}
