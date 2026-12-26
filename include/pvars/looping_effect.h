#ifndef PVARS_LOOPING_EFFECT_H
#define PVARS_LOOPING_EFFECT_H

#include "structs/moby_blocks.h"

/*
 * Class 2804.
 * Its update: looping_effect_update.
 */
typedef struct LoopingEffectVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x40];
    /* 0x060 */ MobySway sway;
    /* 0x110 */ u8 pad_110[0x10];
    /* 0x120 */ s32 strength;
    /* 0x124 */ u8 pad_124[0xC];
} LoopingEffectVars;

typedef char LoopingEffectVarsSizeCheck[(sizeof(LoopingEffectVars) == 0x130) ? 1 : -1];

#endif /* PVARS_LOOPING_EFFECT_H */
