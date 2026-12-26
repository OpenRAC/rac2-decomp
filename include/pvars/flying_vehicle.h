#ifndef PVARS_FLYING_VEHICLE_H
#define PVARS_FLYING_VEHICLE_H

#include "structs/moby_blocks.h"

/*
 * Class 2493.
 * Its update: flying_vehicle_update.
 */
typedef struct FlyingVehicleVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ MobyRide ride;
    /* 0x180 */ s32 pilot;
    /* 0x184 */ s32 path;
    /* 0x188 */ f32 extra_accel;
    /* 0x18C */ f32 turn_velocity;
    /* 0x190 */ s32 cuboid_index_190;
    /* 0x194 */ s32 cuboid_index_194;
    /* 0x198 */ u8 pad_198[0x10];
    /* 0x1A8 */ f32 angle_1A8;
    /* 0x1AC */ f32 angle_1AC;
    /* 0x1B0 */ f32 start_position[4];
    /* 0x1C0 */ f32 angle_1C0;
    /* 0x1C4 */ f32 roll;
    /* 0x1C8 */ f32 pitch;
    /* 0x1CC */ f32 height;
    /* 0x1D0 */ s32 roll_speed;
    /* 0x1D4 */ s32 pitch_speed;
    /* 0x1D8 */ s32 height_speed;
    /* 0x1DC */ s32 sound;
    /* 0x1E0 */ u8 pad_1E0[0x10];
} FlyingVehicleVars;

typedef char FlyingVehicleVarsSizeCheck[(sizeof(FlyingVehicleVars) == 0x1F0) ? 1 : -1];

#endif /* PVARS_FLYING_VEHICLE_H */
