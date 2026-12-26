#ifndef PVARS_ELEVATOR_PLATFORM_H
#define PVARS_ELEVATOR_PLATFORM_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ElevatorPlatformVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ u8 pad_64[0x8];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 original_height;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 sound;
    /* 0x7C */ s32 unk_7C;
} ElevatorPlatformVars;

#endif /* PVARS_ELEVATOR_PLATFORM_H */
