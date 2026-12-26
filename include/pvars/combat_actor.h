#ifndef PVARS_COMBAT_ACTOR_H
#define PVARS_COMBAT_ACTOR_H

#include "structs/moby_blocks.h"

/*
 * Class 2850.
 * Its update: combat_actor_update.
 */
typedef struct CombatActorVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ AimTarget aim;
    /* 0x220 */ u8 pad_220[0x280];
    /* 0x4A0 */ f32 target[4];
    /* 0x4B0 */ void *unk_4B0;
    /* 0x4B4 */ f32 unk_4B4;
    /* 0x4B8 */ u8 pad_4B8[0xC];
    /* 0x4C4 */ s32 unk_4C4;
    /* 0x4C8 */ u8 pad_4C8[0x4];
    /* 0x4CC */ f32 unk_4CC;
    /* 0x4D0 */ s32 unk_4D0;
    /* 0x4D4 */ s32 unk_4D4;
    /* 0x4D8 */ s32 unk_4D8;
    /* 0x4DC */ u8 pad_4DC[0x8];
    /* 0x4E4 */ s32 unk_4E4;
    /* 0x4E8 */ s16 unk_4E8;
    /* 0x4EA */ s16 unk_4EA;
    /* 0x4EC */ s16 unk_4EC;
    /* 0x4EE */ s16 sub_state;
    /* 0x4F0 */ s16 unk_4F0;
    /* 0x4F2 */ u8 pad_4F2[0xE];
} CombatActorVars;

typedef char CombatActorVarsSizeCheck[(sizeof(CombatActorVars) == 0x500) ? 1 : -1];

#endif /* PVARS_COMBAT_ACTOR_H */
