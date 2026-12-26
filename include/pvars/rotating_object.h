#ifndef PVARS_ROTATING_OBJECT_H
#define PVARS_ROTATING_OBJECT_H

#include "structs/moby_blocks.h"

/*
 * Class 4464.
 * Its update: rotating_object_update.
 */
typedef struct RotatingObjectVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 range;
    /* 0x74 */ f32 speed;
    /* 0x78 */ s32 timer;
    /* 0x7C */ u32 original;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ void *unk_84;
    /* 0x88 */ Moby *child;
    /* 0x8C */ u8 pad_8C[0x4];
    /* 0x90 */ s32 slot;
    /* 0x94 */ u8 pad_94[0xC];
} RotatingObjectVars;

typedef char RotatingObjectVarsSizeCheck[(sizeof(RotatingObjectVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_ROTATING_OBJECT_H */
