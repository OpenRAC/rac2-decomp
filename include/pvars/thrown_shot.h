#ifndef PVARS_THROWN_SHOT_H
#define PVARS_THROWN_SHOT_H

#include "common.h"

struct Moby;

/*
 * Class 2715.
 * Its update: thrown_shot_update.
 */
typedef struct ThrownShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 sound_slot;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ s32 frames;
    /* 0x20 */ s32 sound;
    /* 0x24 */ s32 start_pitch;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ struct Moby *hit_object;
    /* 0x3C */ s32 weapon_slot;
    /* 0x40 */ s32 weapon_class;
    /* 0x44 */ s32 effect_slot;
} ThrownShotVars;

#endif /* PVARS_THROWN_SHOT_H */
