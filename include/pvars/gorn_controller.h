#ifndef PVARS_GORN_CONTROLLER_H
#define PVARS_GORN_CONTROLLER_H

#include "common.h"

/*
 * Class 4511.
 * Its update: UpdateGornController.
 */
typedef struct GornControllerVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ s32 linked_moby;
    /* 0x24 */ s32 moby;
    /* 0x28 */ s32 next_moby;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ s32 path;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x18];
    /* 0x50 */ s32 timer_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0xC];
    /* 0x64 */ s32 timer_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 timer_6C;
} GornControllerVars;

typedef char GornControllerVarsSizeCheck[(sizeof(GornControllerVars) == 0x70) ? 1 : -1];

#endif /* PVARS_GORN_CONTROLLER_H */
