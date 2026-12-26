#ifndef PVARS_JOBA_SHOT2_H
#define PVARS_JOBA_SHOT2_H

#include "structs/moby_blocks.h"

/*
 * Class 3616.
 * Its update: joba_shot_update.
 */
typedef struct JobaShot2Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ MoveController move;
    /* 0x110 */ u8 pad_110[0x10];
    /* 0x120 */ TargetInfo info;
    /* 0x150 */ s32 duration;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ void *unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ void *unk_164;
    /* 0x168 */ u8 pad_168[0x4];
    /* 0x16C */ s16 lifetime;
    /* 0x16E */ u16 unk_16E;
    /* 0x170 */ s32 sound;
    /* 0x174 */ u8 pad_174[0xC];
} JobaShot2Vars;

typedef char JobaShot2VarsSizeCheck[(sizeof(JobaShot2Vars) == 0x180) ? 1 : -1];

#endif /* PVARS_JOBA_SHOT2_H */
