#ifndef PVARS_TUMBLING_FIGHTER_H
#define PVARS_TUMBLING_FIGHTER_H

#include "structs/moby_blocks.h"

/*
 * Class 3403.
 * Its update: UpdateTumbleAndFireStates.
 */
typedef struct TumblingFighterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ u8 pad_070[0x10];
    /* 0x080 */ MoveController move;
    /* 0x170 */ HitReaction reaction;
    /* 0x220 */ u8 pad_220[0x1];
    /* 0x221 */ u8 unk_221;
    /* 0x222 */ u8 pad_222[0x3F];
    /* 0x261 */ u8 unk_261;
    /* 0x262 */ u8 pad_262[0x3E];
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x14];
    /* 0x2D0 */ s32 fire_timer;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 sway;
    /* 0x2E0 */ f32 sway_step;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x2];
    /* 0x2EE */ s16 unk_2EE;
} TumblingFighterVars;

typedef char TumblingFighterVarsSizeCheck[(sizeof(TumblingFighterVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_TUMBLING_FIGHTER_H */
