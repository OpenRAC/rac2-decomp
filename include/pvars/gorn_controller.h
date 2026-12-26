#ifndef PVARS_GORN_CONTROLLER_H
#define PVARS_GORN_CONTROLLER_H

#include "common.h"

/*
 * Class 4511.
 * Its update: UpdateGornController.
 */
typedef struct GornControllerVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 linked_moby;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ s32 path;
    /* 0x34 */ u8 pad_34[0x1C];
    /* 0x50 */ s32 timer_50;
    /* 0x54 */ u8 pad_54[0x10];
    /* 0x64 */ s32 timer_64;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 timer_6C;
} GornControllerVars;

typedef char GornControllerVarsSizeCheck[(sizeof(GornControllerVars) == 0x70) ? 1 : -1];

#endif /* PVARS_GORN_CONTROLLER_H */
