#ifndef PVARS_JOBA_SLIDING_DOOR_H
#define PVARS_JOBA_SLIDING_DOOR_H

#include "structs/moby_blocks.h"

/*
 * Classes 2929, 2930, 2931, 2932, 3192.
 * Its update: joba_sliding_door_update.
 */
typedef struct JobaSlidingDoorVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ s32 cuboid_index;
    /* 0x64 */ s32 delay;
    /* 0x68 */ f32 distance;
    /* 0x6C */ s32 linked_moby;
    /* 0x70 */ s32 sound;
    /* 0x74 */ u8 pad_74[0xC];
} JobaSlidingDoorVars;

typedef char JobaSlidingDoorVarsSizeCheck[(sizeof(JobaSlidingDoorVars) == 0x80) ? 1 : -1];

#endif /* PVARS_JOBA_SLIDING_DOOR_H */
