#ifndef PVARS_PROGRESS_H
#define PVARS_PROGRESS_H

#include "common.h"

/*
 * Class 3114.
 * Its update: tabora_progress_update.
 */
typedef struct ProgressVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 area;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0xC];
} ProgressVars;

typedef char ProgressVarsSizeCheck[(sizeof(ProgressVars) == 0x40) ? 1 : -1];

#endif /* PVARS_PROGRESS_H */
