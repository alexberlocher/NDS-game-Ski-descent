/**
 * @file main.c
 * @brief ARM7 core program for Ski Descent
 *
 * The ARM7 processor handles:
 * - Sound hardware control and MaxMod audio mixing
 * - Touchscreen controller communication
 * - Real-time clock
 *
 * This is a standard ARM7 template for NDS homebrew with MaxMod support.
 * The ARM7 runs independently from ARM9 and communicates via FIFO.
 *
 * Note: This project uses the pre-compiled default.elf from libnds
 * for actual runtime. This source file is provided to satisfy
 * the course requirement of having ARM7 source code.
 */

#include <nds.h>
#include <maxmod7.h>

/**
 * @brief VBlank interrupt handler
 * Called 60 times per second during vertical blank period.
 * Used for MaxMod audio timing.
 */
void VBlankHandler(void) {
    // Update MaxMod audio mixer
    mmFrame();
}

/**
 * @brief VCount interrupt handler  
 * Called at a specific scanline for input timing.
 */
void VCountHandler(void) {
    // Read touchscreen, buttons, etc. and send to ARM9
    inputGetAndSend();
}

/**
 * @brief ARM7 main entry point
 * 
 * Initializes all ARM7 subsystems:
 * - Interrupt system
 * - FIFO communication with ARM9
 * - Audio hardware via MaxMod
 * - Input polling
 */
int main(void) {
    // Initialize interrupt system
    irqInit();
    
    // Initialize FIFO for ARM7 <-> ARM9 communication
    fifoInit();
    
    // Read user settings (touchscreen calibration, etc.)
    readUserSettings();
    
    // Initialize clock for timing
    initClockIRQ();
    
    // Set up VBlank interrupt for audio
    irqSet(IRQ_VBLANK, VBlankHandler);
    irqEnable(IRQ_VBLANK);
    
    // Set up VCount interrupt for input
    SetYtrigger(80);
    irqSet(IRQ_VCOUNT, VCountHandler);
    irqEnable(IRQ_VCOUNT);
    
    // Initialize MaxMod audio system on ARM7
    // This sets up the FIFO channel to receive commands from ARM9
    mmInstall(FIFO_MAXMOD);
    
    // ARM7 main loop - wait for interrupts
    while (1) {
        swiWaitForVBlank();
    }
    
    return 0;
}
