#ifndef PVARS_NOTAK_WANDERING_CREATURE_H
#define PVARS_NOTAK_WANDERING_CREATURE_H

#include "structs/moby_blocks.h"

/*
 * Class 3504.
 * Its update: wandering_l06_creature_update.
 */
typedef struct NotakWanderingCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0xB0];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 pad_2C4[0x4];
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x14];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x10];
    /* 0x310 */ s16 unk_310;
    /* 0x312 */ s16 unk_312;
    /* 0x314 */ s16 unk_314;
    /* 0x316 */ s16 unk_316;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ f32 unk_320;
    /* 0x324 */ u8 pad_324[0x1C];
} NotakWanderingCreatureVars;

typedef char NotakWanderingCreatureVarsSizeCheck[(sizeof(NotakWanderingCreatureVars) == 0x340) ? 1 : -1];

#endif /* PVARS_NOTAK_WANDERING_CREATURE_H */
