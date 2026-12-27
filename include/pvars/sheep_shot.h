#ifndef PVARS_SHEEP_SHOT_H
#define PVARS_SHEEP_SHOT_H

#include "common.h"

/*
 * Class 3754.
 * Its update: flying_shot_update_l00.
 */
typedef struct SheepShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 frames_left;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 effect_slot;
    /* 0x20 */ void *owner;
} SheepShotVars;

#endif /* PVARS_SHEEP_SHOT_H */
