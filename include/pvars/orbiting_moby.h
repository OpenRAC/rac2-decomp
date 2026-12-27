#ifndef PVARS_ORBITING_MOBY_H
#define PVARS_ORBITING_MOBY_H

#include "structs/moby_blocks.h"

/*
 * Class 3072.
 * Its update: orbiting_moby_update.
 */
typedef struct OrbitingMobyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ f32 orbit_out[4];
    /* 0x060 */ f32 orbit_forward[4];
    /* 0x070 */ f32 orbit_side[4];
    /* 0x080 */ f32 trail_pos[8][4];
    /* 0x100 */ f32 trail_rot[8][4];
    /* 0x180 */ f32 orbit_speed;
    /* 0x184 */ f32 orbit_angle;
    /* 0x188 */ f32 tilt;
    /* 0x18C */ s32 timer;
    /* 0x190 */ s32 count;
    /* 0x194 */ s32 trail_index;
    /* 0x198 */ f32 phase;
    /* 0x19C */ s32 last_frame;
    /* 0x1A0 */ u8 pad_1A0[0x10];
} OrbitingMobyVars;

typedef char OrbitingMobyVarsSizeCheck[(sizeof(OrbitingMobyVars) == 0x1B0) ? 1 : -1];

#endif /* PVARS_ORBITING_MOBY_H */
