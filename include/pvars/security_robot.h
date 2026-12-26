#ifndef PVARS_SECURITY_ROBOT_H
#define PVARS_SECURITY_ROBOT_H

#include "structs/moby_blocks.h"

/*
 * Class 3480.
 * Its update: security_robot_update.
 */
typedef struct SecurityRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ u8 pad_230[0x81];
    /* 0x2B1 */ u8 unk_2B1;
    /* 0x2B2 */ u8 unk_2B2;
    /* 0x2B3 */ u8 pad_2B3[0x1D];
    /* 0x2D0 */ f32 unit_2D0;
    /* 0x2D4 */ f32 unit_2D4;
    /* 0x2D8 */ f32 unit_2D8;
    /* 0x2DC */ u8 pad_2DC[0x14];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x30];
    /* 0x330 */ f32 unk_330[4];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ void *partner;
    /* 0x354 */ s32 child;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ u8 pad_364[0x2];
    /* 0x366 */ s16 unk_366;
    /* 0x368 */ s16 unk_368;
    /* 0x36A */ s16 unk_36A;
    /* 0x36C */ s16 mode;
    /* 0x36E */ s16 active;
} SecurityRobotVars;

typedef char SecurityRobotVarsSizeCheck[(sizeof(SecurityRobotVars) == 0x370) ? 1 : -1];

#endif /* PVARS_SECURITY_ROBOT_H */
