#ifndef PVARS_VEHICLE_HANDLE_H
#define PVARS_VEHICLE_HANDLE_H

#include "common.h"

/*
 * Class 2309 (MOBY_CLASS_GLIDER).
 * Its update: glider_flight_update.
 */
typedef struct VehicleHandleVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 pad_48[0x8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x8];
    /* 0x6C */ s32 checkpoint_index;
    /* 0x70 */ u8 pad_70[0x10];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ u8 pad_90[0x20];
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x14];
    /* 0xC8 */ s32 cuboid_index;
    /* 0xCC */ u8 pad_CC[0x4];
} VehicleHandleVars;

typedef char VehicleHandleVarsSizeCheck[(sizeof(VehicleHandleVars) == 0xD0) ? 1 : -1];

#endif /* PVARS_VEHICLE_HANDLE_H */
