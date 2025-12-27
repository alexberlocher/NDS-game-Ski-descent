/**
 * @file graphic_sub.c
 * @brief Sub engine graphics implementation for Ski Descent (Bottom Screen)
 * 
 * Implements the menu/control dashboard rendering.
 */

#include "graphic_sub.h"
#include <stdio.h>

// Console for bottom screen text
PrintConsole bottomConsole;

/**
 * Touch zones as defined in STRUCTURE.md:
 * | Zone       | X Range | Y Range | Action         |
 * | Start/Play | 88-168  | 60-100  | Start/Resume   |
 * | Pause      | 88-168  | 110-150 | Pause game     |
 * | Speed Up   | 180-240 | 60-100  | Increase speed |
 * | Speed Down | 180-240 | 110-150 | Decrease speed |
 */
TouchZone zone_start    = { 88, 60, 168, 100 };   // START/PLAY/RESUME
TouchZone zone_pause    = { 88, 110, 168, 150 };  // PAUSE
TouchZone zone_speedUp  = { 180, 60, 240, 100 };  // SPEED UP
TouchZone zone_speedDown = { 180, 110, 240, 150 }; // SPEED DOWN

/**
 * @brief Initialize the Sub Engine (Bottom Screen)
 * 
 * Sets up:
 * - Video mode MODE_0_2D (text backgrounds)
 * - VRAM bank C for sub BG
 * - Console for text display
 */
void graphics_sub_init(void) {
    // Enable VRAM bank C for sub engine backgrounds
    VRAM_C_CR = VRAM_ENABLE          // Enable the bank
              | VRAM_C_SUB_BG;       // Map to sub engine BG
    
    // Configure sub engine in mode 0 (2D) with BG0 active
    // BG0 = Menu/UI display
    REG_DISPCNT_SUB = MODE_0_2D 
                    | DISPLAY_BG0_ACTIVE;
    
    // Configure BG0 for menu (text layer)
    REG_BG0CNT_SUB = BG_32x32        // 256x256 pixels (32x32 tiles)
                   | BG_COLOR_16     // 4bpp (16 colors)
                   | BG_MAP_BASE(31) // Map at VRAM offset 31
                   | BG_TILE_BASE(0) // Tiles at VRAM offset 0
                   | BG_PRIORITY(0); // Highest priority
    
    // Initialize scroll registers to 0
    REG_BG0HOFS_SUB = 0;
    REG_BG0VOFS_SUB = 0;
    
    // Initialize console on sub screen for text output
    consoleInit(&bottomConsole, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, false, true);
}

/**
 * @brief Draw the menu screen based on game state
 */
void graphics_sub_drawMenu(GameState state) {
    consoleSelect(&bottomConsole);
    consoleClear();
    
    switch (state) {
        case STATE_MENU:
            iprintf("\n\n");
            iprintf("    ========================\n");
            iprintf("    ||   SKI DESCENT     ||\n");
            iprintf("    ========================\n");
            iprintf("\n\n");
            iprintf("       [ TOUCH TO START ]\n");
            iprintf("\n\n\n");
            iprintf("    [SLOW]         [FAST]\n");
            iprintf("\n");
            iprintf("    Speed: NORMAL\n");
            break;
            
        case STATE_PLAYING:
            iprintf("\n\n");
            iprintf("       === PLAYING ===\n");
            iprintf("\n\n");
            iprintf("       [ TOUCH TO PAUSE ]\n");
            iprintf("\n\n\n");
            iprintf("    [SLOW]         [FAST]\n");
            iprintf("\n");
            iprintf("    Use LEFT/RIGHT to steer\n");
            break;
            
        case STATE_PAUSED:
            iprintf("\n\n");
            iprintf("       === PAUSED ===\n");
            iprintf("\n\n");
            iprintf("       [ TOUCH TO RESUME ]\n");
            iprintf("\n\n\n");
            iprintf("    [SLOW]         [FAST]\n");
            break;
            
        case STATE_GAME_OVER:
            iprintf("\n\n");
            iprintf("      === GAME OVER ===\n");
            iprintf("\n\n");
            iprintf("       [ TOUCH TO RESTART ]\n");
            iprintf("\n\n\n");
            iprintf("    Your run has ended!\n");
            break;
    }
}

/**
 * @brief Highlight a touched button (visual feedback)
 */
void graphics_sub_highlightButton(TouchZone* zone) {
    // For text console, we can't easily highlight
    // This will be implemented with proper tile graphics later
    (void)zone;  // Suppress unused warning
}

/**
 * @brief Update speed indicator on menu
 */
void graphics_sub_updateSpeed(int speed) {
    consoleSelect(&bottomConsole);
    
    // Position cursor at speed display line
    iprintf("\x1b[13;4H");  // Row 13, Column 4
    
    if (speed <= 1) {
        iprintf("Speed: SLOW  ");
    } else if (speed >= 4) {
        iprintf("Speed: FAST  ");
    } else {
        iprintf("Speed: NORMAL");
    }
}

/**
 * @brief Clear the sub screen
 */
void graphics_sub_clear(void) {
    consoleSelect(&bottomConsole);
    consoleClear();
}
