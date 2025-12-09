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

// Global game state
Game game;

/**
 * @brief Main entry point
 */
int main(void) {
    // =====================
    // INITIALIZATION
    // =====================
    
    // Power on 2D graphics engines
    powerOn(POWER_ALL_2D);
    
    // Set main screen to top, sub screen to bottom
    lcdMainOnTop();
    
    // Initialize graphics engines
    graphics_main_init();  // Top screen - gameplay
    graphics_sub_init();   // Bottom screen - menu
    
    // Initialize game state
    game_init(&game);
    
    // Initialize input system
    input_init();
    
    // Draw initial menu
    graphics_sub_drawMenu(game.state);
    
    // =====================
    // MAIN GAME LOOP
    // =====================
    while (1) {
        // Wait for VBlank (sync to 60fps)
        swiWaitForVBlank();
        
        // Scan input (keypad + touchscreen)
        scanKeys();
        
        // Process input based on current state
        input_update(&game);
        
        // Update game logic
        game_update(&game);
        
        // Update graphics based on state
        if (game.state == STATE_PLAYING) {
            // Scroll the background
            graphics_main_scroll(game.distance);
            
            // Update HUD
            graphics_main_updateHUD(game.score, game.distance);
        }
    }
    
    return 0;
}
