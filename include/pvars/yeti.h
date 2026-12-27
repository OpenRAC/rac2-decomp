#ifndef PVARS_YETI_H
#define PVARS_YETI_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum YetiBehavior {
    YETI_IS_HIDDEN = 0,
    YETI_IS_CALM = 1,
    YETI_FIGHTS = 2,
    YETI_WAS_HIT = 3
};

/* Moby.state */
enum YetiState {
    YETI_STANDS = 1,
    YETI_ENDS_WALK = 3,
    YETI_LANDS = 7,
    YETI_WALKS_BACK = 8,
    YETI_COMES_UP = 10,
    YETI_SHAKES_OFF_SNOW = 11,
    YETI_CHASES = 14,
    YETI_POUNCES = 15,
    YETI_HITS = 16,
    YETI_FOLLOWS_THROUGH = 17,
    YETI_PAUSES = 24
};

/*
 * Class 4304 (MOBY_CLASS_YETI).
 * Its update: yeti_update.
 */
typedef struct YetiVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 range[4];
    /* 0x220 */ s32 aim_target;
    /* 0x224 */ f32 near_range;
    /* 0x228 */ s32 aim_target_2;
    /* 0x22C */ f32 far_range;
    /* 0x230 */ s32 hit_delay;
    /* 0x234 */ u8 pad_234[0x4];
    /* 0x238 */ s32 timer_238;
    /* 0x23C */ u8 pad_23C[0x4];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 pad_254[0x10];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ f32 turn_speed;
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ s32 sees_target;
    /* 0x27C */ s32 sees_target_2;
    /* 0x280 */ f32 look_goal[4];
    /* 0x290 */ f32 walk_goal[4];
    /* 0x2A0 */ u8 pad_2A0[0x80];
} YetiVars;

typedef char YetiVarsSizeCheck[(sizeof(YetiVars) == 0x320) ? 1 : -1];

#endif /* PVARS_YETI_H */
