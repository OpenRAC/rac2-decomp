#ifndef PVARS_SWAMP_MONSTER_EYE_H
#define PVARS_SWAMP_MONSTER_EYE_H

#include "structs/moby_blocks.h"

/*
 * Class 2702 (MOBY_CLASS_SWAMP_MONSTER_I_EYE).
 * Its update: swamp_monster_eye_update.
 */
typedef struct SwampMonsterEyeVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x4];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u32 unk_AC;
    /* 0xB0 */ s32 group;
    /* 0xB4 */ u32 unk_B4;
    /* 0xB8 */ u8 pad_B8[0x4];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x8];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 request_key_D0;
    /* 0xD4 */ s32 request_key_D4;
    /* 0xD8 */ s32 request_D8;
    /* 0xDC */ s32 request_DC;
} SwampMonsterEyeVars;

typedef char SwampMonsterEyeVarsSizeCheck[(sizeof(SwampMonsterEyeVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_EYE_H */
