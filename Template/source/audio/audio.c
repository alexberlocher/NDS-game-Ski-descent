/**
 * @file audio.c
 * @brief Audio management implementation for Ski Descent
 *
 * Implements music and sound effect playback using MaxMod (libmm9).
 * - bgm.xm: Background music (XM tracker format)
 * - rock.wav: Sound effect when hitting a rock
 * - tree_snowman.wav: Sound effect when hitting a tree or snowman
 *
 * Note: MaxMod on NDS uses ARM7 for audio mixing, ARM9 just sends commands.
 * No need to call mmFrame() on ARM9 - it's handled automatically.
 */

#include "audio.h"
#include "soundbank.h"
#include "soundbank_bin.h"

void audio_init(void) {
    // Initialize MaxMod with the soundbank
    // Note: Do NOT call soundEnable() - MaxMod handles this internally
    mmInitDefaultMem((mm_addr)soundbank_bin);

    // Load the background music module FIRST
    mmLoad(MOD_BGM);

    // Load sound effects into memory for faster playback
    mmLoadEffect(SFX_ROCK);
    mmLoadEffect(SFX_TREE_SNOWMAN);
}

void audio_update(void) {
    // No-op for now: MaxMod runs on ARM7; nothing needed each frame on ARM9
}

void audio_playMusic(void) {
    // Start background music (looping)
    mmStart(MOD_BGM, MM_PLAY_LOOP);
    // Set volume (range 0...1024) - lowered to make SFX more audible
    mmSetModuleVolume(400);
}

void audio_stopMusic(void) {
    // Stop background music (module only, not effects)
    // mmStop() stops the module, effects continue playing
    mmStop();
}

void audio_pauseMusic(void) {
    // Pause music by setting volume to 0 (keeps position)
    mmSetModuleVolume(0);
}

void audio_resumeMusic(void) {
    // Resume music by restoring volume
    mmSetModuleVolume(400);
}

void audio_playSfxRock(void) {
    // Play rock collision sound with higher volume
    mm_sound_effect sfx = {
        { SFX_ROCK },      // id
        (int)(1.0f * 1024), // rate (1.0 = normal speed)
        0,                  // handle
        255,                // volume (0-255, max)
        128                 // panning (0=left, 128=center, 255=right)
    };
    mmEffectEx(&sfx);
}

void audio_playSfxTreeSnowman(void) {
    // Play tree/snowman collision sound with higher volume
    mm_sound_effect sfx = {
        { SFX_TREE_SNOWMAN }, // id
        (int)(1.0f * 1024),   // rate (1.0 = normal speed)
        0,                     // handle
        255,                   // volume (0-255, max)
        128                    // panning (0=left, 128=center, 255=right)
    };
    mmEffectEx(&sfx);
}
