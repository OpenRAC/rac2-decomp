#ifndef PVARS_ORBITING_SHARD_H
#define PVARS_ORBITING_SHARD_H

#include "common.h"

/*
 * Class 4509.
 * Its update: orbiting_shard_update.
 */
typedef struct OrbitingShardVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 timer;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 pad_50[0xC];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ s32 lifetime;
    /* 0x68 */ s32 side;
    /* 0x6C */ s32 counter;
    /* 0x70 */ f32 damage;
} OrbitingShardVars;

#endif /* PVARS_ORBITING_SHARD_H */
