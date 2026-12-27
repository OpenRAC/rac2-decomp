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
    /* 0x1C */ f32 yaw;
    /* 0x20 */ f32 spin_speed;
    /* 0x24 */ s16 life;
    /* 0x26 */ u8 homing;
    /* 0x27 */ u8 age;
    /* 0x28 */ f32 spin;
    /* 0x2C */ s32 history_index;
    /* 0x30 */ f32 forward[4];
    /* 0x40 */ f32 target_offset[4];
    /* 0x50 */ s32 sound;
    /* 0x54 */ s32 handle;
} HomingShot3799Vars;

#endif /* PVARS_HOMING_SHOT3799_H */
