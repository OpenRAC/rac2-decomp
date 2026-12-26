#ifndef PVARS_FLYING_BOSS_H
#define PVARS_FLYING_BOSS_H

#include "structs/moby_blocks.h"

/*
 * Class 4785.
 * Its update: flying_boss_update.
 */
typedef struct FlyingBossVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x7];
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 pad_5A[0xA];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 timer;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 sound;
    /* 0x84 */ u8 pad_84[0xC];
} FlyingBossVars;

typedef char FlyingBossVarsSizeCheck[(sizeof(FlyingBossVars) == 0x90) ? 1 : -1];

#endif /* PVARS_FLYING_BOSS_H */
