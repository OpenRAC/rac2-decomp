#ifndef PVARS_TODANO_HERO_TRACKING_H
#define PVARS_TODANO_HERO_TRACKING_H

#include "common.h"

/*
 * Class 2154.
 * Its update: hero_tracking_head_update.
 */
typedef struct TodanoHeroTrackingVars {
    /* 0x000 */ u8 pad_000[0x60];
    /* 0x060 */ f32 unk_060;
    /* 0x064 */ u8 pad_064[0x4];
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ u8 pad_06C[0x74];
    /* 0x0E0 */ f32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0x4];
    /* 0x0E8 */ f32 unk_0E8;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ u8 pad_108[0x8];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 effect_id;
    /* 0x118 */ u8 pad_118[0x18];
} TodanoHeroTrackingVars;

typedef char TodanoHeroTrackingVarsSizeCheck[(sizeof(TodanoHeroTrackingVars) == 0x130) ? 1 : -1];

#endif /* PVARS_TODANO_HERO_TRACKING_H */
