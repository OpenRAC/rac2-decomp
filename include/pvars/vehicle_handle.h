#ifndef PVARS_VEHICLE_HANDLE_H
#define PVARS_VEHICLE_HANDLE_H

#include "common.h"

/*
 * Class 2309 (MOBY_CLASS_GLIDER).
 * Its update: glider_flight_update.
 */
typedef struct VehicleHandleVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 turn_speed[4];
    /* 0x20 */ f32 bounce_velocity[4];
    /* 0x30 */ f32 local_velocity[4];
    /* 0x40 */ f32 approach_velocity;
    /* 0x44 */ f32 lean_y_speed;
    /* 0x48 */ f32 lean_velocity[2];
    /* 0x50 */ s32 boost_frames;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 lean_x;
    /* 0x60 */ f32 lean_y;
    /* 0x64 */ u8 pad_64[0x8];
    /* 0x6C */ s32 checkpoint_index;
    /* 0x70 */ s32 effects[4];
    /* 0x80 */ f32 goal[4];
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 timer_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 slots_A0[2];
    /* 0xA8 */ u8 aim_values[8];
    /* 0xB0 */ s32 hit_delay;
    /* 0xB4 */ u8 pad_B4[0x14];
    /* 0xC8 */ s32 cuboid_index;
    /* 0xCC */ u8 pad_CC[0x4];
} VehicleHandleVars;

typedef char VehicleHandleVarsSizeCheck[(sizeof(VehicleHandleVars) == 0xD0) ? 1 : -1];

#endif /* PVARS_VEHICLE_HANDLE_H */
