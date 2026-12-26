#ifndef PVARS_SNIVELAK_ACTIVATION_H
#define PVARS_SNIVELAK_ACTIVATION_H

#include "structs/moby_blocks.h"

/*
 * Class 3893.
 * Its update: UpdateSnivelakActivationAndDebris.
 */
typedef struct SnivelakActivationVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ BreakableParts parts;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ u8 pad_23C[0x2];
    /* 0x23E */ s16 timer;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x48];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x1C];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x78];
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ u8 pad_338[0x18];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
} SnivelakActivationVars;

typedef char SnivelakActivationVarsSizeCheck[(sizeof(SnivelakActivationVars) == 0x360) ? 1 : -1];

#endif /* PVARS_SNIVELAK_ACTIVATION_H */
