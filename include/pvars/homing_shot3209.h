#ifndef PVARS_HOMING_SHOT3209_H
#define PVARS_HOMING_SHOT3209_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3209.
 * Its update: homing_shot_update_4_l00.
 */
typedef struct HomingShot3209Vars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 shot_age;
    /* 0x18 */ void *save_record;
    /* 0x1C */ struct Moby *target;
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 effect_slot;
    /* 0x38 */ s32 timer;
} HomingShot3209Vars;

#endif /* PVARS_HOMING_SHOT3209_H */
