#ifndef PVARS_ARANOS_PRISON_GUARD_H
#define PVARS_ARANOS_PRISON_GUARD_H

#include "structs/moby_blocks.h"

/*
 * Class 4395.
 * Its update: guard_l14_update.
 */
typedef struct AranosPrisonGuardVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s32 path;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ f32 joint_position[4];
    /* 0x230 */ u8 pad_230[0xB0];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 pad_2FC[0x4];
    /* 0x300 */ s8 area300[16];
    /* 0x310 */ s16 unk_310;
    /* 0x312 */ s16 unk_312;
    /* 0x314 */ s16 unk_314;
    /* 0x316 */ s16 unk_316;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ f32 unk_320;
    /* 0x324 */ f32 scale;
    /* 0x328 */ f32 angle;
    /* 0x32C */ f32 blend;
    /* 0x330 */ s32 stamp;
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ s16 unk_338;
    /* 0x33A */ s16 timer;
    /* 0x33C */ u8 pad_33C[0x4];
} AranosPrisonGuardVars;

typedef char AranosPrisonGuardVarsSizeCheck[(sizeof(AranosPrisonGuardVars) == 0x340) ? 1 : -1];

#endif /* PVARS_ARANOS_PRISON_GUARD_H */
