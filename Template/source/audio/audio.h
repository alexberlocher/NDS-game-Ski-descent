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
 * @brief Update audio system (call every frame)
 * Required for MaxMod to process music events.
 */
void audio_update(void);

/**
 * @brief Start playing background music
 */
void audio_playMusic(void);

/**
 * @brief Stop background music
 */
void audio_stopMusic(void);

/**
 * @brief Pause background music (keeps position)
 */
void audio_pauseMusic(void);

/**
 * @brief Resume background music
 */
void audio_resumeMusic(void);

/**
 * @brief Play rock collision sound effect
 */
void audio_playSfxRock(void);

/**
 * @brief Play tree/snowman collision sound effect
 */
void audio_playSfxTreeSnowman(void);

#endif // AUDIO_H
