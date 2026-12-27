#ifndef STRUCTS_VEHICLES_VEHICLE_UPDATE_RIDDEN_H
#define STRUCTS_VEHICLES_VEHICLE_UPDATE_RIDDEN_H

#include "common.h"
#include "structs/move_query.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 ridden_vehicle;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
} VehicleVars;

typedef union {
    MoveQuery query;
    struct {
        Vec4f angles, adjusted, transform[4];
    } attachment;
} UpdateWorkspace;

#endif
