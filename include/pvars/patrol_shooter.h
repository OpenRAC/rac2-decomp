#ifndef PVARS_PATROL_SHOOTER_H
#define PVARS_PATROL_SHOOTER_H

#include "structs/moby_blocks.h"

/*
 * Class 3002.
 * Its update: patrol_shooter_update.
 */
typedef struct PatrolShooterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ AimTarget aim;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ s32 unk_22C;
    /* 0x230 */ u8 pad_230[0x4];
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 pad_240[0xA];
    /* 0x24A */ s16 unk_24A;
    /* 0x24C */ s16 timer;
    /* 0x24E */ u8 pad_24E[0xA];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x204];
    /* 0x460 */ f32 unk_460[4];
    /* 0x470 */ f32 unk_470;
    /* 0x474 */ f32 brake;
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ f32 unk_47C;
    /* 0x480 */ s32 node_count;
    /* 0x484 */ u8 pad_484[0xE];
    /* 0x492 */ s16 unk_492;
    /* 0x494 */ f32 unk_494;
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ u8 pad_49C[0x6C];
    /* 0x508 */ f32 unk_508;
    /* 0x50C */ u8 pad_50C[0x7C];
    /* 0x588 */ f32 unk_588;
    /* 0x58C */ u8 pad_58C[0x14];
    /* 0x5A0 */ s32 unk_5A0;
    /* 0x5A4 */ f32 goal_yaw;
    /* 0x5A8 */ s32 unk_5A8;
    /* 0x5AC */ f32 distance;
    /* 0x5B0 */ f32 goal[4];
    /* 0x5C0 */ s32 unk_5C0;
    /* 0x5C4 */ s32 unk_5C4;
    /* 0x5C8 */ s32 unk_5C8;
    /* 0x5CC */ u8 pad_5CC[0x4];
} PatrolShooterVars;

typedef char PatrolShooterVarsSizeCheck[(sizeof(PatrolShooterVars) == 0x5D0) ? 1 : -1];

#endif /* PVARS_PATROL_SHOOTER_H */
