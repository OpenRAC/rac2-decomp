#ifndef PVARS_GADGETRON_HOUND_H
#define PVARS_GADGETRON_HOUND_H

#include "structs/moby_blocks.h"

/*
 * Class 4022 (MOBY_CLASS_GADGETRON_HOUND_OF_CUDDLY_DEATH).
 * Its update: gadgetron_hound_update.
 */
typedef struct GadgetronHoundVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ u8 pad_110[0x110];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 pad_234[0xC];
    /* 0x240 */ AimTarget aim;
    /* 0x260 */ u8 pad_260[0x68];
    /* 0x2C8 */ f32 angle;
    /* 0x2CC */ u8 pad_2CC[0x14];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ u8 pad_2F0[0x8];
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ s16 unk_300;
    /* 0x302 */ u8 pad_302[0x4];
    /* 0x306 */ s16 unk_306;
    /* 0x308 */ u8 pad_308[0x4];
    /* 0x30C */ f32 unk_30C;
    /* 0x310 */ u8 pad_310[0x4];
    /* 0x314 */ f32 delay;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0xC];
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ s32 unk_32C;
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ u8 pad_334[0xC];
} GadgetronHoundVars;

typedef char GadgetronHoundVarsSizeCheck[(sizeof(GadgetronHoundVars) == 0x340) ? 1 : -1];

#endif /* PVARS_GADGETRON_HOUND_H */
