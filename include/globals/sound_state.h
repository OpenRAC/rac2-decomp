#ifndef GLOBALS_SOUND_STATE_H
#define GLOBALS_SOUND_STATE_H
#include "common.h"

/* The record of g_sound_state: 0x70 stride sound slots (was gSoundState). */
typedef struct SoundState {
    /* 0x000 */ s8 header[112];
    /* 0x070 */ u8 pad_070[0x1730];
    /* 0x17A0 */ u32 handles[4];
} SoundState;

#endif
