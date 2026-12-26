#ifndef PVARS_SHOT_H
#define PVARS_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3545.
 * Its update: shot_l11_update.
 */
typedef struct ShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 life_scale;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 spin_speed;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 frames;
} ShotVars;

#endif /* PVARS_SHOT_H */
