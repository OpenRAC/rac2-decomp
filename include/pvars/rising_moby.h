#ifndef PVARS_RISING_MOBY_H
#define PVARS_RISING_MOBY_H

#include "structs/moby_blocks.h"

/*
 * Classes 2401, 3719.
 * Its update: rising_moby_update.
 */
typedef struct RisingMobyVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ u8 pad_60[0x30];
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x1C];
} RisingMobyVars;

typedef char RisingMobyVarsSizeCheck[(sizeof(RisingMobyVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_RISING_MOBY_H */
