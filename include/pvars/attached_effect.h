#ifndef PVARS_ATTACHED_EFFECT_H
#define PVARS_ATTACHED_EFFECT_H

#include "structs/moby_blocks.h"

/*
 * Class 2486.
 * Its update: attached_effect_update.
 */
typedef struct AttachedEffectVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x3C];
    /* 0x05C */ s32 unk_05C;
    /* 0x060 */ MobySway sway;
    /* 0x110 */ u8 pad_110[0x10];
} AttachedEffectVars;

typedef char AttachedEffectVarsSizeCheck[(sizeof(AttachedEffectVars) == 0x120) ? 1 : -1];

#endif /* PVARS_ATTACHED_EFFECT_H */
