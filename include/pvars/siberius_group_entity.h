#ifndef PVARS_SIBERIUS_GROUP_ENTITY_H
#define PVARS_SIBERIUS_GROUP_ENTITY_H

#include "structs/moby_blocks.h"

/*
 * Class 3357.
 * Its update: group_entity_update.
 */
typedef struct SiberiusGroupEntityVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ AimTarget aim;
    /* 0x120 */ MoveController move;
    /* 0x210 */ u8 pad_210[0x4];
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ u16 lives_left;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x10];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 pad_254[0xC];
    /* 0x260 */ void *platform;
    /* 0x264 */ s32 slot;
    /* 0x268 */ u8 pad_268[0x18];
} SiberiusGroupEntityVars;

typedef char SiberiusGroupEntityVarsSizeCheck[(sizeof(SiberiusGroupEntityVars) == 0x280) ? 1 : -1];

#endif /* PVARS_SIBERIUS_GROUP_ENTITY_H */
