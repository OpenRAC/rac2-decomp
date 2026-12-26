#ifndef PVARS_SNIVELAK_AIMING_AND_DEBRIS_H
#define PVARS_SNIVELAK_AIMING_AND_DEBRIS_H

#include "structs/moby_blocks.h"

/*
 * Class 3771.
 * Its update: UpdateSnivelakAimingAndDebris.
 */
typedef struct SnivelakAimingAndDebrisVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x1];
    /* 0x211 */ u8 unk_211;
    /* 0x212 */ u8 pad_212[0x3E];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s16 unk_25C;
    /* 0x25E */ s16 timer;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ f32 unk_26C;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ void *created;
    /* 0x278 */ u8 pad_278[0x10];
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ u8 pad_290[0x4];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ f32 speed_b;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
} SnivelakAimingAndDebrisVars;

typedef char SnivelakAimingAndDebrisVarsSizeCheck[(sizeof(SnivelakAimingAndDebrisVars) == 0x2C0) ? 1 : -1];

#endif /* PVARS_SNIVELAK_AIMING_AND_DEBRIS_H */
