#ifndef PVARS_LOOPING_EFFECT_H
#define PVARS_LOOPING_EFFECT_H

#include "structs/moby_blocks.h"

/*
 * Class 2804.
 * Its update: looping_effect_update.
 */
typedef struct LoopingEffectVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0xB0];
    /* 0x0D0 */ s32 unk_0D0;
    /* 0x0D4 */ s32 unk_0D4;
    /* 0x0D8 */ u8 pad_0D8[0x28];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 pad_104[0x1C];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ u8 pad_124[0xC];
} LoopingEffectVars;

typedef char LoopingEffectVarsSizeCheck[(sizeof(LoopingEffectVars) == 0x130) ? 1 : -1];

#endif /* PVARS_LOOPING_EFFECT_H */
