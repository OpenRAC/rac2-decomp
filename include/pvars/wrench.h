#ifndef PVARS_WRENCH_H
#define PVARS_WRENCH_H

#include "common.h"

/*
 * Class 71.
 * Its update: wrench_update.
 */
typedef struct WrenchVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 timer;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ u8 pad_7A[0x2];
    /* 0x7C */ s16 unk_7C;
} WrenchVars;

#endif /* PVARS_WRENCH_H */
