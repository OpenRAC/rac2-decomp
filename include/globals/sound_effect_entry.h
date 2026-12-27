#ifndef GLOBALS_SOUND_EFFECT_ENTRY_H
#define GLOBALS_SOUND_EFFECT_ENTRY_H
#include "common.h"

/* One entry of g_point_lights_l09: 32-byte entries. */
typedef struct SoundEffectEntry {
    /* 0x000 */ f32 dimensions[3];
    /* 0x00C */ s32 flags;
    /* 0x010 */ f32 position[4];
} SoundEffectEntry;

#endif
