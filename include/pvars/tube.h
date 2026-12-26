#ifndef PVARS_TUBE_H
#define PVARS_TUBE_H

#include "common.h"

/*
 * Class 2437 (MOBY_CLASS_TUBE_START).
 * Its update: tube_start_update.
 */
typedef struct TubeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} TubeVars;

typedef char TubeVarsSizeCheck[(sizeof(TubeVars) == 0x40) ? 1 : -1];

#endif /* PVARS_TUBE_H */
