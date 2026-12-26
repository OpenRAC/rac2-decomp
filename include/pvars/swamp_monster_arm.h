#ifndef PVARS_SWAMP_MONSTER_ARM_H
#define PVARS_SWAMP_MONSTER_ARM_H

#include "structs/moby_blocks.h"

/*
 * Class 2701 (MOBY_CLASS_SWAMP_MONSTER_I_ARM).
 * Its update: swamp_monster_arm_update.
 */
typedef struct SwampMonsterArmVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ AimTarget aim;
    /* 0x080 */ u8 pad_080[0x20];
    /* 0x0A0 */ f32 push[2];
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ u8 pad_0AC[0x4];
    /* 0x0B0 */ s32 body_index;
    /* 0x0B4 */ u8 pad_0B4[0x8];
    /* 0x0BC */ s32 attack_delay;
    /* 0x0C0 */ s32 rest_delay;
    /* 0x0C4 */ s32 timer_C4;
    /* 0x0C8 */ u8 pad_0C8[0x10];
    /* 0x0D8 */ void *shared_delay;
    /* 0x0DC */ u8 is_first_frame;
    /* 0x0DD */ u8 pad_0DD[0x13];
    /* 0x0F0 */ s32 aim_target;
    /* 0x0F4 */ u8 pad_0F4[0xC];
} SwampMonsterArmVars;

typedef char SwampMonsterArmVarsSizeCheck[(sizeof(SwampMonsterArmVars) == 0x100) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_ARM_H */
