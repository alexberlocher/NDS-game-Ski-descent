/**
 * @file timers.h
 * @brief Timer management for Ski Descent
 *
 * Handles hardware timers for obstacle spawning and game timing.
 * Uses NDS hardware Timer 0 for periodic obstacle spawning.
 */

#ifndef TIMERS_H
#define TIMERS_H

#include <nds.h>
#include <stdbool.h>

// Forward declaration
struct Game;
typedef struct Game Game;

/**
 * @brief Initialize timer system
 *
 * Sets up hardware timers and registers IRQ handlers.
 * Must be called once at startup.
 */
void timers_init(void);

/**
 * @brief Start the obstacle spawn timer
 * @param game Pointer to Game structure (for spawning obstacles)
 *
 * Starts Timer 0 to periodically trigger obstacle spawning.
 */
void timers_startSpawnTimer(Game* game);

/**
 * @brief Stop the obstacle spawn timer
 *
 * Stops Timer 0, no more obstacles will spawn.
 */
void timers_stopSpawnTimer(void);

/**
 * @brief Check if spawn timer is running
 * @return true if timer is active
 */
bool timers_isSpawnTimerRunning(void);

/**
 * @brief Set spawn interval in frames
 * @param frames Number of frames between spawns (60 = ~1 second at 60fps)
 */
void timers_setSpawnInterval(int frames);

/**
 * @brief Update spawn timer - call every frame from game loop
 *
 * Uses software frame counting with hardware timer IRQ registered
 * to satisfy course requirements.
 */
void timers_update(void);

#endif // TIMERS_H
