/**
 * @file main.c
 * @brief Main entry point for Ski Descent
 *
 * Initializes all systems and runs the main game loop.
 */

#include <nds.h>
#include <stdio.h>

// Include our modules
#include "game/game.h"
#include "graphics/graphics_main.h"
#include "graphics/graphic_sub.h"
#include "input/input.h"
#include "timers/timers.h"
#include "audio/audio.h"
#include "utils/storage.h"

// Global game state
static Game game;

// Storage availability flag
bool storageAvailable = false;

/**
 * @brief Main entry point
 */
int main(void) {
    // =====================
    // INITIALIZATION
    // =====================
    // Note: libnds default ARM7 already initializes IRQ and FIFO
    // Do NOT call irqInit() or fifoInit() manually - it breaks MaxMod!

    // Set main screen to top, sub screen to bottom
    lcdMainOnTop();

    // Initialize graphics engines (do this BEFORE storage to show something on screen)
    graphics_main_init();  // Top screen - gameplay
    graphics_sub_init();   // Bottom screen - menu

    // Initialize game state
    game_init(&game);

    // Initialize FAT filesystem for high score storage
    // Note: May hang on some emulators - works on real hardware and melonDS
    storageAvailable = storage_init();
    if (storageAvailable) {
        game.highScore = storage_loadHighScore();
    }

    // Initialize audio system
    audio_init();

    // Initialize input system
    input_init();

    // Initialize timer system
    timers_init();

    // Draw initial menu with high score
    graphics_sub_drawMenu(game.state);
    if (storageAvailable) {
        graphics_sub_updateHighScore(game.highScore);
    }

    // =====================
    // MAIN GAME LOOP (Slide pattern: VBlank -> scanKeys -> process)
    // =====================
    GameState previousState = game.state;

    while (1) {
        // 1. Wait for VBlank FIRST (sync with hardware)
        swiWaitForVBlank();

        // Update audio system (MaxMod)
        audio_update();

        // 2. Scan keys after VBlank
        scanKeys();

        // 3. Process input (touchRead inside)
        input_update(&game);

        // 4. Update game logic
        game_update(&game);

        // 5. Update spawn timer
        if (game.state == STATE_PLAYING) {
            timers_update();
        }

        // 6. Update graphics
        if (game.state == STATE_PLAYING) {
            graphics_main_scroll(game.distance);
            graphics_main_updateHUD(game.score, game.distance, game.highScore);
            graphics_main_drawGame(&game.player, &game.obstacles);
        }

        // 7. Handle state transitions for high score saving
        if (previousState != game.state) {
            // Just entered GAME_OVER - save high score
            if (game.state == STATE_GAME_OVER && storageAvailable) {
                if (game.score > game.highScore) {
                    game.highScore = game.score;
                    storage_saveHighScore(game.highScore);
                }
                graphics_sub_updateHighScore(game.highScore);
            }
            previousState = game.state;
        }
    }

    return 0;
}
