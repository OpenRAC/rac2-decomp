#ifndef PVARS_PULSING_PLATFORM_LINKED_H
#define PVARS_PULSING_PLATFORM_LINKED_H

#include "structs/moby_blocks.h"

/*
 * Class 3195.
 * Its update: pulsing_platform_linked_update.
 */
typedef struct PulsingPlatformLinkedVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 has_target;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 target_index;
    /* 0x6C */ f32 wave_phase;
    /* 0x70 */ f32 phase;
    /* 0x74 */ s32 sound;
    /* 0x78 */ u8 pad_78[0x8];
    /* 0x80 */ f32 home[4];
} PulsingPlatformLinkedVars;

typedef char PulsingPlatformLinkedVarsSizeCheck[(sizeof(PulsingPlatformLinkedVars) == 0x90) ? 1 : -1];

#endif /* PVARS_PULSING_PLATFORM_LINKED_H */
