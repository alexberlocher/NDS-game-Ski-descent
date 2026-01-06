/**
 * @file input.c
 * @brief Input handling implementation for Ski Descent
 *
 * Implements keypad and touchscreen input processing.
 * Supports button-based touch zones for Play/Pause and Speed Up/Down.
 */

#include "input.h"
#include "../graphics/graphic_sub.h"
#include "../game/player.h"
#include "../timers/timers.h"

// Speed limits: 1=Low, 2=Medium, 3=High, 4=Max
#define MIN_SPEED 1
#define MAX_SPEED 4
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

    // Configure START button to trigger interrupt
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
    return (touch->px | touch->py) != 0;
}

/**
 * @brief Handle Play/Pause/Resume button based on current state
 * Play and Pause share the same button position
 */
static void handleActionButton(Game* game) {
    switch (game->state) {
        case STATE_MENU:
            // Start game
            game_setState(game, STATE_PLAYING);
            timers_startSpawnTimer(game);
            graphics_sub_drawMenu(game->state);
            graphics_sub_updateSpeed(game->scrollSpeed);
            break;

        case STATE_PLAYING:
            // Pause game
            game_setState(game, STATE_PAUSED);
            graphics_sub_drawMenu(game->state);
            graphics_sub_updateSpeed(game->scrollSpeed);
            break;

        case STATE_PAUSED:
            // Resume game
            game_setState(game, STATE_PLAYING);
            graphics_sub_drawMenu(game->state);
            graphics_sub_updateSpeed(game->scrollSpeed);
            break;

        case STATE_GAME_OVER:
            // Restart game
            game_reset(game);
            timers_startSpawnTimer(game);
            graphics_sub_drawMenu(game->state);
            graphics_sub_updateSpeed(game->scrollSpeed);
            break;
    }
}

/**
 * @brief Handle Speed Up button touch
 */
static void handleSpeedUpButton(Game* game) {
    if (game->scrollSpeed < MAX_SPEED) {
        game->scrollSpeed++;
        graphics_sub_updateSpeed(game->scrollSpeed);
    }
}

/**
 * @brief Handle Speed Down button touch
 */
static void handleSpeedDownButton(Game* game) {
    if (game->scrollSpeed > MIN_SPEED) {
        game->scrollSpeed--;
        graphics_sub_updateSpeed(game->scrollSpeed);
    }
}

/**
 * @brief Update input and process actions
 *
 * Handles:
 * - Touchscreen: Play/Pause button, Speed Up/Down buttons
 * - Keypad: Left/Right for steering, START for pause/resume, UP/DOWN for speed
 */
void input_update(Game* game) {
    // Read touch coordinates
    touchPosition touch;
    touchRead(&touch);

    // Check if touch is valid
    bool isTouching = (touch.px || touch.py);

    // Only process NEW touch (not held from last frame)
    if (isTouching && !wasTouching) {
        int button = graphics_sub_getTouchedButton(&touch);

        switch (button) {
            case BTN_ID_PLAY:
                // Play/Pause share same button - handleActionButton checks state
                handleActionButton(game);
                break;

            case BTN_ID_SPEED_UP:
                handleSpeedUpButton(game);
                break;

            case BTN_ID_SPEED_DOWN:
                handleSpeedDownButton(game);
                break;

            default:
                break;
        }
    }
    wasTouching = isTouching;

    // Handle keypad input
    u32 keysPressed = keysDown();
    u32 keysHeldNow = keysHeld();

    // A button actions based on state
    if (keysPressed & KEY_A) {
        handleActionButton(game);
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

        // Start button to pause
        if (startKeyPressed || (keysPressed & KEY_START)) {
            startKeyPressed = false;
            game_setState(game, STATE_PAUSED);
            graphics_sub_drawMenu(game->state);
            graphics_sub_updateSpeed(game->scrollSpeed);
        }
    }

    // START button to resume from pause
    if (game->state == STATE_PAUSED && startKeyPressed) {
        startKeyPressed = false;
        game_setState(game, STATE_PLAYING);
        graphics_sub_drawMenu(game->state);
        graphics_sub_updateSpeed(game->scrollSpeed);
    }
}
