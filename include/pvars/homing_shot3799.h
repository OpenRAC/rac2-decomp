#ifndef PVARS_HOMING_SHOT3799_H
#define PVARS_HOMING_SHOT3799_H

#include "common.h"

/*
 * Class 3799.
 * Its update: homing_l00_shot_update_3.
 */
typedef struct HomingShot3799Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 length;
} HomingShot3799Vars;

#endif /* PVARS_HOMING_SHOT3799_H */
