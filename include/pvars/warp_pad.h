#ifndef PVARS_WARP_PAD_H
#define PVARS_WARP_PAD_H

#include "common.h"

/*
 * Class 3804.
 * Its update: warp_pad_update.
 */
typedef struct WarpPadVars {
    /* 0x00 */ s32 chunk;
    /* 0x04 */ s32 target_index;
    /* 0x08 */ s32 notice_kind;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 chunk_state;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 voice_index;
    /* 0x1C */ u8 pad_1C[0x4];
} WarpPadVars;

typedef char WarpPadVarsSizeCheck[(sizeof(WarpPadVars) == 0x20) ? 1 : -1];

#endif /* PVARS_WARP_PAD_H */
