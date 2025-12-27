/**
 * @file storage.c
 * @brief Secondary storage implementation for Ski Descent
 *
 * Implements high score persistence using libfat.
 * The FAT library allows reading/writing files on the NDS SD card.
 */

#include "storage.h"
#include <stdio.h>
#include <string.h>

// Flag to track if FAT filesystem is initialized
static bool fatInitialized = false;

bool storage_init(void) {
    // Initialize libfat for SD card access
    // fatInitDefault() automatically detects and mounts the SD card
    if (fatInitDefault()) {
        fatInitialized = true;
        return true;
    }

    fatInitialized = false;
    return false;
}

bool storage_isAvailable(void) {
    return fatInitialized;
}

int storage_loadHighScore(void) {
    // Check if FAT is available
    if (!fatInitialized) {
        return 0;
    }

    // Open file for reading in binary mode
    FILE* file = fopen(HIGHSCORE_FILE, "rb");
    if (file == NULL) {
        // File doesn't exist yet, return 0 as default
        return 0;
    }

    // Read the high score
    int highScore = 0;
    size_t bytesRead = fread(&highScore, sizeof(int), 1, file);
    fclose(file);

    // Return 0 if read failed
    if (bytesRead != 1) {
        return 0;
    }

    return highScore;
}

bool storage_saveHighScore(int score) {
    // Check if FAT is available
    if (!fatInitialized) {
        return false;
    }

    // Load current high score to compare
    int currentHighScore = storage_loadHighScore();

    // Only save if new score is higher
    if (score <= currentHighScore) {
        return true; // Not an error, just no need to save
    }

    // Open file for writing in binary mode
    FILE* file = fopen(HIGHSCORE_FILE, "wb");
    if (file == NULL) {
        return false;
    }

    // Write the new high score
    size_t bytesWritten = fwrite(&score, sizeof(int), 1, file);
    fclose(file);

    return (bytesWritten == 1);
}
