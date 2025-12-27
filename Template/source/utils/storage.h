/**
 * @file storage.h
 * @brief Secondary storage for Ski Descent (Optional Peripheral)
 *
 * Handles high score save/load using libfat for SD card access.
 * Uses FAT (File Allocation Table) filesystem on the NDS SD card.
 */

#ifndef STORAGE_H
#define STORAGE_H

#include <nds.h>
#include <fat.h>
#include <stdbool.h>

#define HIGHSCORE_FILE "/ski_descent_highscore.dat"

/**
 * @brief Initialize the FAT filesystem
 * @return true if initialization successful, false otherwise
 *
 * Must be called once at program startup before any file operations.
 * Initializes libfat to access the SD card.
 */
bool storage_init(void);

/**
 * @brief Save high score to SD card
 * @param score The score to save
 * @return true if save successful, false otherwise
 *
 * Compares with existing high score and only saves if new score is higher.
 */
bool storage_saveHighScore(int score);

/**
 * @brief Load high score from SD card
 * @return The saved high score, or 0 if no save exists
 */
int storage_loadHighScore(void);

/**
 * @brief Check if FAT filesystem is available
 * @return true if FAT is initialized and ready
 */
bool storage_isAvailable(void);

#endif // STORAGE_H
