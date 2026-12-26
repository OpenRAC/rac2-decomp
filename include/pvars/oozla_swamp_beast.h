#ifndef PVARS_OOZLA_SWAMP_BEAST_H
#define PVARS_OOZLA_SWAMP_BEAST_H

#include "structs/moby_blocks.h"

/*
 * Class 2466 (MOBY_CLASS_MUTANT_SWAMP_BEAST).
 * Its update: mutant_swamp_beast_update.
 */
typedef struct OozlaSwampBeastVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ f32 movement_step;
    /* 0x218 */ f32 angular_step;
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ u8 pad_250[0x68];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x14];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x8];
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ u8 pad_310[0x10];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0x8];
    /* 0x32C */ s32 handle;
    /* 0x330 */ s32 timer;
    /* 0x334 */ u8 pad_334[0x8];
    /* 0x33C */ void *unk_33C;
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 pad_344[0x8];
    /* 0x34C */ f32 height;
    /* 0x350 */ u32 unk_350;
    /* 0x354 */ u8 pad_354[0x8];
    /* 0x35C */ u8 unk_35C;
    /* 0x35D */ u8 unk_35D;
    /* 0x35E */ u8 pad_35E[0x6];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ void *unk_368;
    /* 0x36C */ void *unk_36C;
    /* 0x370 */ void *unk_370;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ f32 range;
    /* 0x38C */ u8 pad_38C[0x4];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ f32 unk_39C;
} OozlaSwampBeastVars;

typedef char OozlaSwampBeastVarsSizeCheck[(sizeof(OozlaSwampBeastVars) == 0x3A0) ? 1 : -1];

#endif /* PVARS_OOZLA_SWAMP_BEAST_H */
