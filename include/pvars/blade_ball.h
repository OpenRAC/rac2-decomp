#ifndef PVARS_BLADE_BALL_H
#define PVARS_BLADE_BALL_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.state */
enum BladeBallState {
    BLADE_BALL_STANDS = 3,
    BLADE_BALL_STARTS_FIGHT = 4,
    BLADE_BALL_WANDERS = 7,
    BLADE_BALL_COMES_CLOSER = 8,
    BLADE_BALL_SHOWS_BLADES = 9,
    BLADE_BALL_LANDS = 10,
    BLADE_BALL_ROLLS_AT_PLAYER = 11,
    BLADE_BALL_HIDES_BLADES = 12
};

/*
 * Class 3134 (MOBY_CLASS_PX6_BLADEBALL).
 * Its update: blade_ball_update.
 */
typedef struct BladeBallVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ s16 flash;
    /* 0x052 */ u16 unk_52;
    /* 0x054 */ u8 pad_054[0xC];
    /* 0x060 */ MoveController move;
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ f32 angle_170;
    /* 0x174 */ f32 angle_174;
    /* 0x178 */ f32 angle_178;
    /* 0x17C */ u8 pad_17C[0x4];
    /* 0x180 */ s32 area;
    /* 0x184 */ struct Moby *target;
    /* 0x188 */ f32 height;
    /* 0x18C */ f32 phase;
    /* 0x190 */ f32 swerve;
    /* 0x194 */ s32 closest;
    /* 0x198 */ f32 speed;
    /* 0x19C */ s32 slot;
    /* 0x1A0 */ u32 color;
    /* 0x1A4 */ u32 color_2;
    /* 0x1A8 */ u32 unk_1A8;
    /* 0x1AC */ u32 is_awake;
    /* 0x1B0 */ u32 aim_target;
    /* 0x1B4 */ u16 unk_1B4;
    /* 0x1B6 */ s16 sees_target;
    /* 0x1B8 */ u16 was_hit;
    /* 0x1BA */ s16 alert_delay;
    /* 0x1BC */ u8 pad_1BC[0x4];
} BladeBallVars;

typedef char BladeBallVarsSizeCheck[(sizeof(BladeBallVars) == 0x1C0) ? 1 : -1];

#endif /* PVARS_BLADE_BALL_H */
