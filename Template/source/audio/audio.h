/**
 * @file audio.h
 * @brief Audio management for Ski Descent
 * 
 * Handles background music and sound effects using maxmod.
 * ARM7 handles audio mixing, ARM9 sends commands.
 */

#ifndef AUDIO_H
#define AUDIO_H

#include <nds.h>
#include <maxmod9.h>

/**
 * @brief Initialize the audio system
 */
void audio_init(void);

/**
 * @brief Start playing background music
 */
void audio_playMusic(void);

/**
 * @brief Stop background music
 */
void audio_stopMusic(void);

/**
 * @brief Play crash sound effect
 */
void audio_playSfxCrash(void);

/**
 * @brief Play beep sound effect
 */
void audio_playSfxBeep(void);

#endif // AUDIO_H
