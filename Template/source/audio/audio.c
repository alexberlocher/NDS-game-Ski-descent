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
    // Ensure DS sound hardware is enabled (amp + mixer)
    soundEnable();

    // Initialize MaxMod with the soundbank
    mmInitDefaultMem((mm_addr)soundbank_bin);

    // Make sure global volumes are at full scale
    mmSetModuleVolume(1024);
    mmSetEffectsVolume(1024);

    // Load sound effects into memory for faster playback
    mmLoadEffect(SFX_ROCK);
    mmLoadEffect(SFX_TREE_SNOWMAN);

    // Load the background music module
    mmLoad(MOD_BGM);
}

void audio_update(void) {
    // No-op for now: MaxMod runs on ARM7; nothing needed each frame on ARM9
}

void audio_playMusic(void) {
    // Start background music (looping)
    mmStart(MOD_BGM, MM_PLAY_LOOP);
}

void audio_stopMusic(void) {
    // Stop background music
    mmStop();
}

void audio_playSfxRock(void) {
    // Play rock collision sound
    mmEffect(SFX_ROCK);
}

void audio_playSfxTreeSnowman(void) {
    // Play tree/snowman collision sound
    mmEffect(SFX_TREE_SNOWMAN);
}
