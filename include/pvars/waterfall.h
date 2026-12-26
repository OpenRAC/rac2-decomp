#ifndef PVARS_WATERFALL_H
#define PVARS_WATERFALL_H

#include "common.h"

struct Moby;

/*
 * Classes 2294 (MOBY_CLASS_WATERFALL), 2295 (MOBY_CLASS_WATERFALL_FROZEN), 2296 (MOBY_CLASS_WATERFALL_FROZEN_2),
 * 2297 (MOBY_CLASS_WATERFALL_FROZEN_3).
 * Its update: UpdateWaterfall.
 */
typedef struct WaterfallVars {
    /* 0x00 */ s32 moby_index;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ struct Moby *child_10;
    /* 0x14 */ struct Moby *child_14;
    /* 0x18 */ struct Moby *child_18;
    /* 0x1C */ u8 is_open;
    /* 0x1D */ u8 rotates;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ s8 sound_slot;
} WaterfallVars;

typedef char WaterfallVarsSizeCheck[(sizeof(WaterfallVars) == 0x20) ? 1 : -1];

#endif /* PVARS_WATERFALL_H */
