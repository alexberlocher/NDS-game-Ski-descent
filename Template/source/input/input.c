/**
 * @file input.c
 * @brief Input handling implementation for Ski Descent
 *
 * Implements keypad and touchscreen input processing.
 * Supports button-based touch zones for Play, Pause, Speed Up/Down.
 */

#include "input.h"
#include "../graphics/graphic_sub.h"
#include "../game/player.h"
#include "../timers/timers.h"
#include <stdio.h>

// Speed limits
#define MIN_SPEED 1
#define MAX_SPEED 5
#define DEFAULT_SPEED 2

// Track if touch was already pressed (to detect new press vs hold)
static bool wasTouching = false;

// Flag set by START key interrupt
static volatile bool startKeyPressed = false;

/**
 * @brief Keys Interrupt Service Routine
 * Called when START button is pressed (hardware interrupt)
 */
void keysISR(void) {
    // Read which key triggered the interrupt
    u16 keys = ~(REG_KEYINPUT);

    if (keys & KEY_START) {
        startKeyPressed = true;
    }
}

/**
 * @brief Initialize input system
 * Sets up keypad interrupt for START button
 */
void input_init(void) {
    wasTouching = false;
    startKeyPressed = false;

    // Configure START button to trigger interrupt (REG_KEYCNT)
    // Bit 14: Enable key interrupt
    // KEY_START: The key to monitor
    REG_KEYCNT = KEY_START | (1 << 14);

    // Set ISR and enable IRQ for keys
    irqSet(IRQ_KEYS, &keysISR);
    irqEnable(IRQ_KEYS);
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
    touchRead(touch);
    // Valid touch if px or py is non-zero
    return (touch->px | touch->py) != 0;
}

/**
 * @brief Handle Play button touch based on current state
 */
static void handlePlayButton(Game* game) {
    switch (game->state) {
        case STATE_MENU:
            // Start game
            game_setState(game, STATE_PLAYING);
            timers_startSpawnTimer(game);
            graphics_sub_drawMenu(game->state);
            break;

        case STATE_PAUSED:
            // Resume game
            game_setState(game, STATE_PLAYING);
            graphics_sub_drawMenu(game->state);
            break;

        case STATE_GAME_OVER:
            // Restart game
            game_reset(game);
            timers_startSpawnTimer(game);
            graphics_sub_drawMenu(game->state);
            break;

        default:
            break;
    }
}

/**
 * @brief Handle Pause button touch
 */
static void handlePauseButton(Game* game) {
    if (game->state == STATE_PLAYING) {
        game_setState(game, STATE_PAUSED);
        graphics_sub_drawMenu(game->state);
    }
}

/**
 * @brief Handle Speed Up button touch
 */
static void handleSpeedUpButton(Game* game) {
    if (game->state == STATE_MENU || game->state == STATE_PLAYING ||
        game->state == STATE_PAUSED) {
        if (game->scrollSpeed < MAX_SPEED) {
            game->scrollSpeed++;
            graphics_sub_updateSpeed(game->scrollSpeed);
        }
    }
}

/**
 * @brief Handle Speed Down button touch
 */
static void handleSpeedDownButton(Game* game) {
    if (game->state == STATE_MENU || game->state == STATE_PLAYING ||
        game->state == STATE_PAUSED) {
        if (game->scrollSpeed > MIN_SPEED) {
            game->scrollSpeed--;
            graphics_sub_updateSpeed(game->scrollSpeed);
        }
    }
}

/**
 * @brief Update input and process actions
 *
 * Handles:
 * - Touchscreen: Button-based input (Play, Pause, Speed Up/Down)
 * - Keypad: Left/Right for steering, START for pause, A for actions
 */
// External reference to bottom console
extern PrintConsole bottomConsole;

void input_update(Game* game) {
    // Read touch coordinates
    touchPosition touch;
    touchRead(&touch);

    // Debug: show touch status on bottom screen
    consoleSelect(&bottomConsole);
    iprintf("\x1b[21;0HT:%3d,%3d S:%d  ", touch.px, touch.py, game->scrollSpeed);

    // Check if touch is valid
    bool isTouching = (touch.px || touch.py);

    // Only process NEW touch (not held from last frame)
    if (isTouching && !wasTouching) {
        // Check which button was touched
        int button = graphics_sub_getTouchedButton(&touch);

        switch (button) {
            case BTN_ID_PLAY:
                handlePlayButton(game);
                break;

            case BTN_ID_PAUSE:
                handlePauseButton(game);
                break;

            case BTN_ID_SPEED_UP:
                handleSpeedUpButton(game);
                break;

            case BTN_ID_SPEED_DOWN:
                handleSpeedDownButton(game);
                break;

            default:
                // No button touched - ignore
                break;
        }
    }
    wasTouching = isTouching;

    // Handle keypad input
    u32 keysPressed = keysDown();   // Keys just pressed this frame
    u32 keysHeldNow = keysHeld();   // Keys currently held

    // A button to start game from menu
    if (game->state == STATE_MENU && (keysPressed & KEY_A)) {
        game_setState(game, STATE_PLAYING);
        timers_startSpawnTimer(game);
        graphics_sub_drawMenu(game->state);
    }

    // Playing state controls
    if (game->state == STATE_PLAYING) {
        // Left/Right movement
        if (keysHeldNow & KEY_LEFT) {
            player_moveLeft(&game->player);
        }
        if (keysHeldNow & KEY_RIGHT) {
            player_moveRight(&game->player);
        }

        // Up/Down for speed control
        if (keysPressed & KEY_UP) {
            handleSpeedUpButton(game);
        }
        if (keysPressed & KEY_DOWN) {
            handleSpeedDownButton(game);
        }

        // Start button to pause (using IRQ flag OR polling)
        if (startKeyPressed || (keysPressed & KEY_START)) {
            startKeyPressed = false;  // Clear IRQ flag
            game_setState(game, STATE_PAUSED);
            graphics_sub_drawMenu(game->state);
        }
    }

    // START button to resume from pause (IRQ)
    if (game->state == STATE_PAUSED && startKeyPressed) {
        startKeyPressed = false;
        game_setState(game, STATE_PLAYING);
        graphics_sub_drawMenu(game->state);
    }

    // A button to restart from game over
    if (game->state == STATE_GAME_OVER && (keysPressed & KEY_A)) {
        game_reset(game);
        timers_startSpawnTimer(game);
        graphics_sub_drawMenu(game->state);
    }
}
