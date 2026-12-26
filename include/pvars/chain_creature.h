#ifndef PVARS_CHAIN_CREATURE_H
#define PVARS_CHAIN_CREATURE_H

#include "structs/moby_blocks.h"

/*
 * Class 3402.
 * Its update: UpdateRotorGroupState.
 */
typedef struct ChainCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ u8 pad_070[0x90];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0xA0];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ u8 pad_1C0[0x164];
    /* 0x324 */ s32 path;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ f32 unk_32C;
    /* 0x330 */ u8 pad_330[0x28];
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ f32 unk_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ s16 unk_370;
    /* 0x372 */ u8 pad_372[0x2];
    /* 0x374 */ s16 unk_374;
    /* 0x376 */ s16 unk_376;
    /* 0x378 */ s16 unk_378;
    /* 0x37A */ u8 pad_37A[0x12];
    /* 0x38C */ s32 sound;
} ChainCreatureVars;

typedef char ChainCreatureVarsSizeCheck[(sizeof(ChainCreatureVars) == 0x390) ? 1 : -1];

#endif /* PVARS_CHAIN_CREATURE_H */
