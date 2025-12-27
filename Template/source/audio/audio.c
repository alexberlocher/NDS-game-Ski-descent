/**
 * @file audio.c
 * @brief Audio management implementation for Ski Descent
 *
 * Implements music and sound effect playback using MaxMod (libmm9).
 *
 * NOTE: Audio is currently disabled because no audio files exist yet.
 * To enable audio:
 * 1. Add .mod/.xm file to audio/music/
 * 2. Add .wav files to audio/sfx/
 * 3. Uncomment the #define AUDIO_ENABLED below
 * 4. Rebuild the project
 */

#include "audio.h"

// Uncomment this line when audio files are added
// #define AUDIO_ENABLED

#ifdef AUDIO_ENABLED
#include "soundbank.h"
#include "soundbank_bin.h"
#endif

void audio_init(void) {
#ifdef AUDIO_ENABLED
    mmInitDefaultMem((mm_addr)soundbank_bin);
#endif
}

void audio_playMusic(void) {
#ifdef AUDIO_ENABLED
    mmStart(MOD_MUSIC, MM_PLAY_LOOP);
#endif
}

void audio_stopMusic(void) {
#ifdef AUDIO_ENABLED
    mmStop();
#endif
}

void audio_playSfxCrash(void) {
#ifdef AUDIO_ENABLED
    mmEffect(SFX_CRASH);
#endif
}

void audio_playSfxBeep(void) {
#ifdef AUDIO_ENABLED
    mmEffect(SFX_BEEP);
#endif
}
