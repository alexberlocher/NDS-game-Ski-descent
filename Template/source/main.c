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
static bool storageAvailable = false;

/**
 * @brief Main entry point
 */
int main(void) {
    // =====================
    // INITIALIZATION
    // =====================
    
    // Initialize IRQ system FIRST - required for touchscreen and audio!
    irqInit();
    irqEnable(IRQ_VBLANK | IRQ_TIMER0 | IRQ_TIMER1);
    
    // Power on all required hardware (2D engines, etc.)
    powerOn(POWER_ALL);
    
    // Set main screen to top, sub screen to bottom
    lcdMainOnTop();

    // Initialize graphics engines (do this BEFORE storage to show something on screen)
    graphics_main_init();  // Top screen - gameplay
    graphics_sub_init();   // Bottom screen - menu

    // Initialize game state
    game_init(&game);

    // Initialize FAT filesystem for high score storage (optional - may hang on some emulators)
    // storageAvailable = storage_init();
    // if (storageAvailable) {
    //     game.highScore = storage_loadHighScore();
    // }

    // Initialize audio system
    audio_init();

    // Initialize input system
    input_init();

    // Initialize timer system
    timers_init();

    // Draw initial menu
    graphics_sub_drawMenu(game.state);
    
    // =====================
    // MAIN GAME LOOP (Slide pattern: VBlank -> scanKeys -> process)
    // =====================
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
            graphics_main_updateHUD(game.score, game.distance);
            graphics_main_drawGame(&game.player, &game.obstacles);
        }
    }
    
    return 0;
}
