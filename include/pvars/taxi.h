#ifndef PVARS_TAXI_H
#define PVARS_TAXI_H

#include "structs/moby_blocks.h"

/*
 * Class 816 (MOBY_CLASS_TAXI).
 * Its update: UpdateRouteMoby.
 */
typedef struct TaxiVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x40];
    /* 0x060 */ f32 unk_060;
    /* 0x064 */ s32 done;
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ u8 pad_06C[0x7C];
    /* 0x0E8 */ f32 unk_0E8;
    /* 0x0EC */ f32 unk_0EC;
    /* 0x0F0 */ u8 pad_0F0[0x8];
    /* 0x0F8 */ s32 table_entry;
    /* 0x0FC */ u8 pad_0FC[0x4];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 pad_104[0x4];
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ u8 pad_10C[0xA4];
} TaxiVars;

typedef char TaxiVarsSizeCheck[(sizeof(TaxiVars) == 0x1B0) ? 1 : -1];

#endif /* PVARS_TAXI_H */
