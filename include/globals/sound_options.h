#ifndef GLOBALS_SOUND_OPTIONS_H
#define GLOBALS_SOUND_OPTIONS_H
#include "common.h"

/* What the player chose for sound (g_subtitles_option). */
typedef struct SoundOptions {
    /* 0x0 */ u8 subtitles;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 pad_2[2];
    /* 0x4 */ s32 is_mono;
    /* 0x8 */ s32 music_volume; /* 0 to 1024 */
    /* 0xC */ s32 effects_volume;
} SoundOptions;

#endif
