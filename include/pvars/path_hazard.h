#ifndef PVARS_PATH_HAZARD_H
#define PVARS_PATH_HAZARD_H

#include "common.h"

struct Moby;

/*
 * Classes 2168, 2221, 2264.
 * Its update: UpdatePathHazard.
 */
typedef struct PathHazardVars {
    /* 0x00 */ s32 path;
    /* 0x04 */ s32 next;
    /* 0x08 */ f32 chain_span;
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 phase_speed;
    /* 0x14 */ f32 pitch_velocity;
    /* 0x18 */ f32 yaw_velocity;
    /* 0x1C */ struct Moby *link;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 shorten;
    /* 0x28 */ f32 phase_offset;
    /* 0x2C */ s32 sound;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 is_linked;
    /* 0x38 */ u8 pad_38[0x58];
} PathHazardVars;

typedef char PathHazardVarsSizeCheck[(sizeof(PathHazardVars) == 0x90) ? 1 : -1];

#endif /* PVARS_PATH_HAZARD_H */
