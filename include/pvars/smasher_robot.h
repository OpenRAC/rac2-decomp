#ifndef PVARS_SMASHER_ROBOT_H
#define PVARS_SMASHER_ROBOT_H

#include "structs/moby_blocks.h"

/*
 * Class 3535.
 * Its update: smasher_robot_update.
 */
typedef struct SmasherRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x230];
    /* 0x470 */ f32 unk_470[4];
    /* 0x480 */ f32 unk_480[4];
    /* 0x490 */ s32 unk_490;
    /* 0x494 */ f32 speed;
    /* 0x498 */ u8 pad_498[0x4];
    /* 0x49C */ f32 angle;
    /* 0x4A0 */ u8 pad_4A0[0x4];
    /* 0x4A4 */ void *target_record;
    /* 0x4A8 */ u8 pad_4A8[0x4];
    /* 0x4AC */ f32 unk_4AC;
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ s32 unk_4B4;
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ u8 pad_4BC[0x8];
    /* 0x4C4 */ s32 unk_4C4;
    /* 0x4C8 */ s16 unk_4C8;
    /* 0x4CA */ s16 unk_4CA;
    /* 0x4CC */ s16 unk_4CC;
    /* 0x4CE */ s16 sub_state;
    /* 0x4D0 */ s16 unk_4D0;
    /* 0x4D2 */ s16 unk_4D2;
    /* 0x4D4 */ u8 pad_4D4[0x8C];
} SmasherRobotVars;

typedef char SmasherRobotVarsSizeCheck[(sizeof(SmasherRobotVars) == 0x560) ? 1 : -1];

#endif /* PVARS_SMASHER_ROBOT_H */
