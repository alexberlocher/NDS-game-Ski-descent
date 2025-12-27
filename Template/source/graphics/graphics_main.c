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
 * - Video mode MODE_0_2D (4 text backgrounds)
 * - VRAM bank A for main BG
 * - BG0 for HUD text display
 * - BG1 for slope background (placeholder - solid color for now)
 */
void graphics_main_init(void) {
    // Enable VRAM bank A for main engine backgrounds
    VRAM_A_CR = VRAM_ENABLE          
              | VRAM_A_MAIN_BG;      // Map to main engine BG
    
    // Configure main engine in mode 0 (2D) with BG0 and BG1 active
    // BG0 = HUD (score display), BG1 = Slope (scrolling background)
    REG_DISPCNT = MODE_0_2D 
                | DISPLAY_BG0_ACTIVE 
                | DISPLAY_BG1_ACTIVE;
    
    // Configure BG0 for HUD (text layer)
    // Using 256x256 size, 4bpp tiles, map base 31, tile base 0
    REG_BG0CNT = BG_32x32            // 256x256 pixels (32x32 tiles)
               | BG_COLOR_16         // 4bpp (16 colors)
               | BG_MAP_BASE(31)     // Map at VRAM offset 31
               | BG_TILE_BASE(0)     // Tiles at VRAM offset 0
               | BG_PRIORITY(0);     // Highest priority (front)
    
    // Configure BG1 for slope (scrolling background)
    REG_BG1CNT = BG_32x32            // 256x256 pixels
               | BG_COLOR_16         // 4bpp (16 colors)
               | BG_MAP_BASE(30)     // Map at VRAM offset 30
               | BG_TILE_BASE(1)     // Tiles at VRAM offset 1
               | BG_PRIORITY(1);     // Behind HUD
    
    // Initialize scroll registers to 0
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    
    // Set up console on BG0 for text output (temporary HUD)
    consoleInit(&topConsole, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, true, true);
    consoleSelect(&topConsole);
    
    // Initial HUD display
    consoleClear();
    iprintf("\x1b[0;0H SKI DESCENT");
    iprintf("\x1b[2;0H Score: 0");
    iprintf("\x1b[3;0H Distance: 0m");
}

/**
 * Scroll the slope background
 * 
 * The NDS uses hardware scrolling via registers.
 * We increment scrollY each frame to simulate moving down the slope.
 */
void graphics_main_scroll(int scrollY) {
    // Set vertical scroll offset for BG1 (slope)
    REG_BG1VOFS = scrollY;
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
