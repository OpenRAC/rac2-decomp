#ifndef PVARS_HOMING_SHOT2748_H
#define PVARS_HOMING_SHOT2748_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2748.
 * Its update: homing_l04_shot_update.
 */
typedef struct HomingShot2748Vars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 shot_age;
    /* 0x18 */ struct Moby *owner;
    /* 0x1C */ struct Moby *target;
} HomingShot2748Vars;

#endif /* PVARS_HOMING_SHOT2748_H */
