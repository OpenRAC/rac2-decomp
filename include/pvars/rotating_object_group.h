#ifndef PVARS_ROTATING_OBJECT_GROUP_H
#define PVARS_ROTATING_OBJECT_GROUP_H

#include "common.h"

/*
 * Class 2408.
 * Its update: UpdateRotatingObjectGroup.
 */
typedef struct RotatingObjectGroupVars {
    /* 0x00 */ s32 ids[4];
    /* 0x10 */ s32 direction;
    /* 0x14 */ f32 initial_height;
    /* 0x18 */ f32 stop_frame;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 duration;
    /* 0x24 */ s32 selected;
    /* 0x28 */ s32 sound;
    /* 0x2C */ f32 turn_speed;
    /* 0x30 */ f32 target_angle;
    /* 0x34 */ u8 pad_34[0x28];
    /* 0x5C */ s32 unk_5C;
} RotatingObjectGroupVars;

#endif /* PVARS_ROTATING_OBJECT_GROUP_H */
