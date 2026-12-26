#ifndef PVARS_PATH_HAZARD_H
#define PVARS_PATH_HAZARD_H

#include "common.h"

/*
 * Classes 2168, 2221, 2264.
 * Its update: UpdatePathHazard.
 */
typedef struct PathHazardVars {
    /* 0x00 */ s32 path;
    /* 0x04 */ u8 pad_04[0x8];
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 phase_speed;
    /* 0x14 */ f32 pitch_velocity;
    /* 0x18 */ f32 yaw_velocity;
    /* 0x1C */ void *link;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 shorten;
    /* 0x28 */ f32 phase_offset;
    /* 0x2C */ u8 pad_2C[0x64];
} PathHazardVars;

typedef char PathHazardVarsSizeCheck[(sizeof(PathHazardVars) == 0x90) ? 1 : -1];

#endif /* PVARS_PATH_HAZARD_H */
