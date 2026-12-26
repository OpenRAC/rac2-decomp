#ifndef PVARS_SNIVELAK_ACTIVATION_H
#define PVARS_SNIVELAK_ACTIVATION_H

#include "structs/moby_blocks.h"

/*
 * Class 3893.
 * Its update: UpdateSnivelakActivationAndDebris.
 */
typedef struct SnivelakActivationVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ BreakableParts parts;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 aim_target;
    /* 0x234 */ f32 attack_range;
    /* 0x238 */ s32 call_delay;
    /* 0x23C */ s16 timer_23C;
    /* 0x23E */ s16 timer;
    /* 0x240 */ s32 sees_target;
    /* 0x244 */ s32 was_hit;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ s32 path;
    /* 0x250 */ JointTurn joint0_turn;
    /* 0x2D0 */ JointTurn joint1_turn;
    /* 0x350 */ s32 aim_target_2;
    /* 0x354 */ s32 sees_target_2;
    /* 0x358 */ f32 base_z;
    /* 0x35C */ u8 pad_35C[0x4];
} SnivelakActivationVars;

typedef char SnivelakActivationVarsSizeCheck[(sizeof(SnivelakActivationVars) == 0x360) ? 1 : -1];

#endif /* PVARS_SNIVELAK_ACTIVATION_H */
