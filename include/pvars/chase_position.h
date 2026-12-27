#ifndef PVARS_CHASE_POSITION_H
#define PVARS_CHASE_POSITION_H

#include "common.h"

struct Moby;

/*
 * A camera that follows with a spring.
 * Its function: cam_update_chase_position.
 */
typedef struct ChasePositionVars {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 follows;
    /* 0x38 */ f32 height;
    /* 0x3C */ f32 height_speed;
} ChasePositionVars;

#endif /* PVARS_CHASE_POSITION_H */
