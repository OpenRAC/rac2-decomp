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
    /* 0x050 */ u8 pad_050[0x7];
    /* 0x057 */ u8 unk_057;
    /* 0x058 */ u8 pad_058[0x8];
    /* 0x060 */ AimTarget aim;
    /* 0x080 */ u8 pad_080[0x28];
    /* 0x0A8 */ s32 unk_0A8;
    /* 0x0AC */ u8 pad_0AC[0x4];
    /* 0x0B0 */ s32 unk_0B0;
    /* 0x0B4 */ u8 pad_0B4[0x8];
    /* 0x0BC */ s32 unk_0BC;
    /* 0x0C0 */ s32 unk_0C0;
    /* 0x0C4 */ u8 pad_0C4[0x14];
    /* 0x0D8 */ void *unk_0D8;
    /* 0x0DC */ u8 unk_0DC;
    /* 0x0DD */ u8 pad_0DD[0x13];
    /* 0x0F0 */ s32 unk_0F0;
    /* 0x0F4 */ u8 pad_0F4[0xC];
} SwampMonsterArmVars;

typedef char SwampMonsterArmVarsSizeCheck[(sizeof(SwampMonsterArmVars) == 0x100) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_ARM_H */
