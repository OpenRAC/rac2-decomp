#ifndef PVARS_TIMED_EFFECT_H
#define PVARS_TIMED_EFFECT_H

#include "common.h"

/*
 * Class 2832.
 * Its update: timed_state_effect_update.
 */
typedef struct TimedEffectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 pool_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 timer;
    /* 0x28 */ u8 pad_28[0x14];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad_40[0x20];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 pad_70[0x10];
    /* 0x80 */ s32 first_delay;
    /* 0x84 */ u8 pad_84[0x10];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ s32 second_delay;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x10];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x14];
    /* 0xD8 */ s32 handle;
    /* 0xDC */ s32 burst_count;
    /* 0xE0 */ f32 origin[4];
} TimedEffectVars;

typedef char TimedEffectVarsSizeCheck[(sizeof(TimedEffectVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_TIMED_EFFECT_H */
