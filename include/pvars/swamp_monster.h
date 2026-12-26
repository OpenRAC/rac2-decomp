#ifndef PVARS_SWAMP_MONSTER_H
#define PVARS_SWAMP_MONSTER_H

#include "structs/moby_blocks.h"

/*
 * Class 2644 (MOBY_CLASS_SWAMP_MONSTER_II).
 * Its update: swamp_monster_update.
 */
typedef struct SwampMonsterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ AimTarget aim;
    /* 0x130 */ MoveController move;
    /* 0x220 */ u8 pad_220[0x80];
    /* 0x2A0 */ f32 target[4];
    /* 0x2B0 */ u8 pad_2B0[0x1C];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 pad_2D0[0xA];
    /* 0x2DA */ s16 unk_2DA;
    /* 0x2DC */ s16 unk_2DC;
    /* 0x2DE */ s16 unk_2DE;
    /* 0x2E0 */ s8 unk_2E0;
    /* 0x2E1 */ u8 attack_stage;
    /* 0x2E2 */ s8 anim_index;
    /* 0x2E3 */ u8 unk_2E3;
    /* 0x2E4 */ void *unk_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ u8 pad_2F0[0x4];
    /* 0x2F4 */ u8 unk_2F4;
    /* 0x2F5 */ u8 pad_2F5[0x3];
    /* 0x2F8 */ s32 held_link_id;
    /* 0x2FC */ u8 pad_2FC[0x4];
    /* 0x300 */ void *unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 linked_moby_id;
    /* 0x30C */ u8 pad_30C[0x4];
    /* 0x310 */ s32 request_key_310;
    /* 0x314 */ s32 request_key_314;
    /* 0x318 */ s32 request_318;
    /* 0x31C */ s32 request_31C;
} SwampMonsterVars;

typedef char SwampMonsterVarsSizeCheck[(sizeof(SwampMonsterVars) == 0x320) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_H */
