#ifndef PVARS_FALLING_CHUNK_H
#define PVARS_FALLING_CHUNK_H

#include "common.h"

/*
 * Class 3032.
 * Its update: falling_chunk_update.
 */
typedef struct FallingChunkVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 lock_mode;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ void *player;
} FallingChunkVars;

#endif /* PVARS_FALLING_CHUNK_H */
