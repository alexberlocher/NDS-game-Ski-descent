/**
 * @file graphics_main.c
 * @brief Main engine graphics implementation for Ski Descent (Top Screen)
 * 
 * Implements the gameplay screen rendering.
 */

#include "graphics_main.h"
#include <stdio.h>

// Background layer IDs
int bg0_hud = 0;
int bg1_slope = 0;

// Console for text-based HUD (temporary - will use tiles later)
PrintConsole topConsole;

/**
 * Sets up:
 * - Video mode MODE_0_2D (4 text backgrounds)
 * - VRAM bank A for main BG
 * - BG0 for HUD text display
 * - BG1 for slope background (placeholder - solid color for now)
 */
void graphics_main_init(void) {
    // Set video mode for Main Engine
    // MODE_0_2D = 4 text/tiled backgrounds available
    videoSetMode(MODE_0_2D);
    
    // Map VRAM bank A to Main Engine backgrounds
    vramSetBankA(VRAM_A_MAIN_BG);
    
    // Initialize BG0 as a text console for HUD
    // This is a simple approach - we can upgrade to proper tiles later
    bg0_hud = bgInit(0, BgType_Text4bpp, BgSize_T_256x256, 31, 0);
    
    // Set up console on BG0 for text output
    consoleInit(&topConsole, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, true, true);
    consoleSelect(&topConsole);
    
    // Initialize BG1 for the slope (scrolling background)
    // Using text mode for now - will load actual tiles later
    bg1_slope = bgInit(1, BgType_Text4bpp, BgSize_T_256x256, 30, 1);
    
    // Set layer priorities (lower = front)
    // HUD (BG0) in front, Slope (BG1) behind
    bgSetPriority(bg0_hud, 0);
    bgSetPriority(bg1_slope, 1);
    
    // Clear the slope background to a light blue/white color (snow)
    // For now, we just have it empty - will add tiles later
    
    // Initial HUD display
    consoleClear();
    iprintf("\x1b[0;0H SKI DESCENT");
    iprintf("\x1b[2;0H Score: 0");
    iprintf("\x1b[3;0H Distance: 0m");
}

/**
 * Scroll the slope background
 * 
 * The NDS uses hardware scrolling, making it very efficient.
 * We increment scrollY each frame to simulate moving down the slope.
 */
void graphics_main_scroll(int scrollY) {
    bgSetScroll(bg1_slope, 0, scrollY);
    bgUpdate();
}

/** HUD display update
 * Uses console text for now - can be upgraded to proper tile graphics.
 */
void graphics_main_updateHUD(int score, int distance) {
    consoleSelect(&topConsole);
    
    // Update score display (row 2)
    iprintf("\x1b[2;0H Score: %d     ", score);
    
    // Update distance display (row 3) - convert pixels to meters
    iprintf("\x1b[3;0H Distance: %dm     ", distance / 100);
}

// Clear the main screen
void graphics_main_clear(void) {
    consoleSelect(&topConsole);
    consoleClear();
}
