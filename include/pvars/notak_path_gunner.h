#ifndef PVARS_NOTAK_PATH_GUNNER_H
#define PVARS_NOTAK_PATH_GUNNER_H

#include "structs/moby_blocks.h"

/*
 * Class 3015.
 * Its update: path_gunner_update.
 */
typedef struct NotakPathGunnerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ BreakableParts parts;
    /* 0x124 */ u8 pad_124[0x6C];
    /* 0x190 */ AimTarget aim;
    /* 0x1B0 */ u8 pad_1B0[0x10];
    /* 0x1C0 */ f32 point[4];
    /* 0x1D0 */ u8 pad_1D0[0x30];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x8];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 movement[4];
    /* 0x240 */ u8 pad_240[0x8];
    /* 0x248 */ s32 timer;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x4];
    /* 0x254 */ s32 sound;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x4];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 cuboid_index;
    /* 0x26C */ s32 desired;
    /* 0x270 */ s32 path;
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ u8 pad_27C[0x14];
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0x4];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ f32 unk_2AC;
    /* 0x2B0 */ u8 pad_2B0[0x64];
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ u8 pad_318[0x1C];
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 unk_33C;
} NotakPathGunnerVars;

typedef char NotakPathGunnerVarsSizeCheck[(sizeof(NotakPathGunnerVars) == 0x340) ? 1 : -1];

#endif /* PVARS_NOTAK_PATH_GUNNER_H */
