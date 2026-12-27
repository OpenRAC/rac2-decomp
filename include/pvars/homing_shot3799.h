#ifndef PVARS_HOMING_SHOT3799_H
#define PVARS_HOMING_SHOT3799_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 3799.
 * Its update: homing_shot_update_3_l00.
 */
typedef struct HomingShot3799Vars {
    /* 0x00 */ f32 last_target[3];
    /* 0x0C */ void *owner;
    /* 0x10 */ Moby *target;
    /* 0x14 */ f32 height;
    /* 0x18 */ f32 length;
} HomingShot3799Vars;

#endif /* PVARS_HOMING_SHOT3799_H */
