#ifndef PVARS_FLAMETHROWER_ROBOT_H
#define PVARS_FLAMETHROWER_ROBOT_H

#include "structs/moby_blocks.h"

/*
 * Class 3131 (MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER).
 * Its update: flamethrower_l02_robot_update.
 */
typedef struct FlamethrowerRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0xA0];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x4];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ u8 pad_2D0[0x4];
    /* 0x2D4 */ void *unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u32 unk_2DC;
    /* 0x2E0 */ s16 unk_2E0;
    /* 0x2E2 */ u16 unk_2E2;
    /* 0x2E4 */ u16 unk_2E4;
    /* 0x2E6 */ u16 unk_2E6;
    /* 0x2E8 */ u16 alert_delay;
    /* 0x2EA */ u8 pad_2EA[0x6];
} FlamethrowerRobotVars;

typedef char FlamethrowerRobotVarsSizeCheck[(sizeof(FlamethrowerRobotVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_FLAMETHROWER_ROBOT_H */
