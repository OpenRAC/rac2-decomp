#ifndef PVARS_ELEVATOR_PLATFORM_H
#define PVARS_ELEVATOR_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Classes 2792, 2793.
 * Its update: elevator_platform_update.
 */
typedef struct ElevatorPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 original_height;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 sound;
    /* 0x7C */ s32 unk_7C;
} ElevatorPlatformVars;

typedef char ElevatorPlatformVarsSizeCheck[(sizeof(ElevatorPlatformVars) == 0x80) ? 1 : -1];

#endif /* PVARS_ELEVATOR_PLATFORM_H */
