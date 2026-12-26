#ifndef PVARS_SPRING_HOLDER_H
#define PVARS_SPRING_HOLDER_H

#include "common.h"

/*
 * Class 2378.
 * Its update: spring_holder_update.
 */
typedef struct SpringHolderVars {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ u8 pad_004[0xE4];
    /* 0x0E8 */ s32 unk_0E8;
    /* 0x0EC */ u8 pad_0EC[0x4];
    /* 0x0F0 */ void *contact;
    /* 0x0F4 */ f32 unk_0F4;
    /* 0x0F8 */ f32 unk_0F8;
    /* 0x0FC */ f32 length;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ s16 timer;
    /* 0x106 */ s16 unk_106;
    /* 0x108 */ s32 slot;
    /* 0x10C */ s32 unk_10C;
} SpringHolderVars;

typedef char SpringHolderVarsSizeCheck[(sizeof(SpringHolderVars) == 0x110) ? 1 : -1];

#endif /* PVARS_SPRING_HOLDER_H */
