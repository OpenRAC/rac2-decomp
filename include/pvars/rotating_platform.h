#ifndef PVARS_ROTATING_PLATFORM_H
#define PVARS_ROTATING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Classes 4348, 4349, 4350.
 * Its update: rotating_platform_update.
 */
typedef struct RotatingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ u8 pad_60[0x8];
    /* 0x68 */ s32 has_started;
    /* 0x6C */ s32 linked_moby;
    /* 0x70 */ s32 sound;
    /* 0x74 */ u8 pad_74[0xC];
} RotatingPlatformVars;

typedef char RotatingPlatformVarsSizeCheck[(sizeof(RotatingPlatformVars) == 0x80) ? 1 : -1];

#endif /* PVARS_ROTATING_PLATFORM_H */
