#ifndef PVARS_CHAINBLADE_H
#define PVARS_CHAINBLADE_H

#include "structs/moby_blocks.h"

/*
 * Class 2552 (MOBY_CLASS_CHAINBLADE).
 * Its update: chainblade_update.
 */
typedef struct ChainbladeVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ AimTarget aim;
    /* 0x220 */ u8 pad_220[0x1];
    /* 0x221 */ u8 unk_221;
    /* 0x222 */ u8 unk_222;
    /* 0x223 */ u8 pad_223[0x1D];
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ u8 pad_24C[0x15];
    /* 0x261 */ u8 unk_261;
    /* 0x262 */ u8 side;
    /* 0x263 */ u8 pad_263[0x1D];
    /* 0x280 */ f32 unk_280;
    /* 0x284 */ f32 unk_284;
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 pad_28C[0x14];
    /* 0x2A0 */ void *unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0xC];
    /* 0x2B0 */ void *unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0xC];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ u8 pad_2E0[0x14];
    /* 0x2F4 */ f32 random_angle;
    /* 0x2F8 */ u8 pad_2F8[0x8];
    /* 0x300 */ Moby *child;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ void *unk_30C;
    /* 0x310 */ Moby *boss;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s16 unk_318;
    /* 0x31A */ s16 unk_31A;
    /* 0x31C */ s16 unk_31C;
    /* 0x31E */ s16 elapsed;
    /* 0x320 */ s16 unk_320;
    /* 0x322 */ s16 unk_322;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ s16 unk_326;
    /* 0x328 */ s16 unk_328;
    /* 0x32A */ s16 unk_32A;
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ s16 timer;
    /* 0x330 */ s8 hit_cooldown;
    /* 0x331 */ u8 pad_331[0x8F];
} ChainbladeVars;

typedef char ChainbladeVarsSizeCheck[(sizeof(ChainbladeVars) == 0x3C0) ? 1 : -1];

#endif /* PVARS_CHAINBLADE_H */
