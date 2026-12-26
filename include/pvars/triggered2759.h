#ifndef PVARS_TRIGGERED2759_H
#define PVARS_TRIGGERED2759_H

#include "common.h"

/*
 * Class 2759.
 * Its update: triggered_turn_update.
 */
typedef struct Triggered2759Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
} Triggered2759Vars;

typedef char Triggered2759VarsSizeCheck[(sizeof(Triggered2759Vars) == 0x20) ? 1 : -1];

#endif /* PVARS_TRIGGERED2759_H */
