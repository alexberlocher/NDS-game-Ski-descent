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

// Previous positions for dirty-rect clearing (prevents full screen clear)
static int prevPlayerCol = -1;
static int prevPlayerRow = -1;
static int prevObsCol[MAX_OBSTACLES];
static int prevObsRow[MAX_OBSTACLES];

/**
 * @brief Draw player and obstacles as text characters
 *
 * Console is 32 columns x 24 rows
 * Screen is 256x192 pixels
 * Each character = 8x8 pixels
 * So: col = x / 8, row = y / 8
 *
 * Uses dirty-rect approach: only clear previous positions instead of
 * clearing entire game area each frame (prevents flickering).
 */
void graphics_main_drawGame(Player* player, ObstacleManager* obstacles) {
    consoleSelect(&topConsole);

    // Clear previous player position (dirty rect)
    if (prevPlayerRow >= 5 && prevPlayerRow < 24 && prevPlayerCol >= 0 && prevPlayerCol < 32) {
        iprintf("\x1b[%d;%dH ", prevPlayerRow, prevPlayerCol);
    }

    // Clear previous obstacle positions
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (prevObsRow[i] >= 5 && prevObsRow[i] < 24 && prevObsCol[i] >= 0 && prevObsCol[i] < 32) {
            iprintf("\x1b[%d;%dH ", prevObsRow[i], prevObsCol[i]);
        }
        prevObsRow[i] = -1;
        prevObsCol[i] = -1;
    }

    // Draw player as "A" character
    int playerCol = player->x / 8;
    int playerRow = player->y / 8;
    if (playerRow >= 5 && playerRow < 24 && playerCol >= 0 && playerCol < 32) {
        iprintf("\x1b[%d;%dHA", playerRow, playerCol);
    }
    prevPlayerCol = playerCol;
    prevPlayerRow = playerRow;

    // Draw obstacles as "X" (tree) or "O" (rock) characters
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (obstacles->obstacles[i].active) {
            int obsCol = obstacles->obstacles[i].x / 8;
            int obsRow = obstacles->obstacles[i].y / 8;
            if (obsRow >= 5 && obsRow < 24 && obsCol >= 0 && obsCol < 32) {
                char symbol = (obstacles->obstacles[i].type == OBSTACLE_TREE) ? 'T' : 'R';
                iprintf("\x1b[%d;%dH%c", obsRow, obsCol, symbol);
            }
            prevObsCol[i] = obsCol;
            prevObsRow[i] = obsRow;
        }
    }
}

/**
 * @brief Reset draw state (call when restarting game)
 */
void graphics_main_resetDrawState(void) {
    prevPlayerCol = -1;
    prevPlayerRow = -1;
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        prevObsCol[i] = -1;
        prevObsRow[i] = -1;
    }

    // Clear game area once
    consoleSelect(&topConsole);
    for (int row = 5; row < 24; row++) {
        iprintf("\x1b[%d;0H                                ", row);
    }
}
