#ifndef PVARS_COUNTDOWN_EXPLOSIVE_H
#define PVARS_COUNTDOWN_EXPLOSIVE_H

#include "structs/moby_blocks.h"

/*
 * Class 2504.
 * Its update: UpdateCountdownExplosive.
 */
typedef struct CountdownExplosiveVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 position[4];
    /* 0x70 */ u32 unk_70;
    /* 0x74 */ u8 pad_74[0x10];
    /* 0x84 */ f32 talk_distance;
    /* 0x88 */ f32 fuse_time;
    /* 0x8C */ u8 pad_8C[0x14];
    /* 0xA0 */ f32 target_position[4];
    /* 0xB0 */ f32 velocity[4];
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ s32 cuboid_index;
    /* 0xC8 */ u8 pad_C8[0xC];
    /* 0xD4 */ s32 timer;
    /* 0xD8 */ f32 phase;
    /* 0xDC */ s32 is_lit;
    /* 0xE0 */ f32 radius;
    /* 0xE4 */ s32 frames;
    /* 0xE8 */ u8 pad_E8[0x8];
} CountdownExplosiveVars;

typedef char CountdownExplosiveVarsSizeCheck[(sizeof(CountdownExplosiveVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_COUNTDOWN_EXPLOSIVE_H */
