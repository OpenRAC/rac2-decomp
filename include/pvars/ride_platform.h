#ifndef PVARS_RIDE_PLATFORM_H
#define PVARS_RIDE_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 2338.
 * Its update: UpdateRidePlatform.
 */
typedef struct RidePlatformVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x40];
    /* 0x090 */ f32 speed_squared;
    /* 0x094 */ s32 path_point;
    /* 0x098 */ f32 yaw_speed;
    /* 0x09C */ f32 pitch_velocity;
    /* 0x0A0 */ f32 roll_velocity;
    /* 0x0A4 */ u8 pad_0A4[0x74];
    /* 0x118 */ f32 bob_offset;
    /* 0x11C */ f32 bob_phase;
    /* 0x120 */ f32 wobble_phase;
    /* 0x124 */ f32 wobble_turn;
    /* 0x128 */ s32 path_ref;
    /* 0x12C */ f32 base_height;
    /* 0x130 */ u8 pad_130[0xB0];
} RidePlatformVars;

typedef char RidePlatformVarsSizeCheck[(sizeof(RidePlatformVars) == 0x1E0) ? 1 : -1];

#endif /* PVARS_RIDE_PLATFORM_H */
