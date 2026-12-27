#ifndef PVARS_MOVING_PLATFORM_H
#define PVARS_MOVING_PLATFORM_H

#include "common.h"
#include "structs/vector.h"

/*
 * Class 2730 (MOBY_CLASS_ELEVATOR), 3401 (MOBY_CLASS_MOVING_PLATFORM), 4470.
 * Its update: moving_platform_update.
 */
typedef struct MovingPlatformVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ VecQuad pos;
    /* 0x70 */ VecQuad rot;
    /* 0x80 */ s32 index;
    /* 0x84 */ f32 duration;
    /* 0x88 */ f32 progress;
    /* 0x8C */ u8 pad_8C[0x2];
    /* 0x8E */ u8 trigger;
    /* 0x8F */ u8 side;
    /* 0x90 */ s32 sound;
} MovingPlatformVars;

#endif /* PVARS_MOVING_PLATFORM_H */
