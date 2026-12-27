#ifndef PVARS_SHEEP_H
#define PVARS_SHEEP_H

#include "structs/moby_blocks.h"

/*
 * Class 3709 (MOBY_CLASS_SHEEP).
 * Its update: sheep_update_l00.
 */
typedef struct SheepVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x8];
    /* 0x58 */ f32 turn_velocity;
    /* 0x5C */ u8 pad_5C[0x14];
    /* 0x70 */ s32 timer;
    /* 0x74 */ u8 pad_74[0xC];
} SheepVars;

typedef char SheepVarsSizeCheck[(sizeof(SheepVars) == 0x80) ? 1 : -1];

#endif /* PVARS_SHEEP_H */
