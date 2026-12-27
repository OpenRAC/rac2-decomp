#ifndef PVARS_PATH_WALKER_H
#define PVARS_PATH_WALKER_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum PathWalkerBehavior {
    PATH_WALKER_IS_CALM = 0,
    PATH_WALKER_IS_ALERT = 1,
    PATH_WALKER_FIGHTS = 2,
    PATH_WALKER_WAS_HIT = 3
};

/* Moby.state */
enum PathWalkerState {
    PATH_WALKER_GOES_TO_HEIGHT = 1,
    PATH_WALKER_HOVERS = 2,
    PATH_WALKER_LOOKS_AROUND = 3,
    PATH_WALKER_FOLLOWS_PATH = 4,
    PATH_WALKER_CHASES = 5,
    PATH_WALKER_STARTS_BLADES = 6,
    PATH_WALKER_PREPARES = 7,
    PATH_WALKER_ATTACKS = 8,
    PATH_WALKER_HAS_HIT = 9,
    PATH_WALKER_ENDS_ATTACK = 10
};

/*
 * Class 2460.
 * Its update: path_walker_update.
 */
typedef struct PathWalkerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ f32 home[4];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 pad_214[0x8];
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ s32 aim_target;
    /* 0x254 */ s32 aim_target_2;
    /* 0x258 */ s32 sees_target;
    /* 0x25C */ s32 sees_target_2;
    /* 0x260 */ u8 pad_260[0x8];
    /* 0x268 */ f32 force_268;
    /* 0x26C */ f32 force_26C;
    /* 0x270 */ s16 call_delay;
    /* 0x272 */ s16 idle_frames;
    /* 0x274 */ u8 pad_274[0x2];
    /* 0x276 */ s16 was_hit;
    /* 0x278 */ u8 pad_278[0x4];
    /* 0x27C */ f32 bob_phase;
    /* 0x280 */ f32 bob_offset;
    /* 0x284 */ f32 wobble_phase;
    /* 0x288 */ f32 wobble_turn;
    /* 0x28C */ f32 lowest_z;
    /* 0x290 */ f32 turn_speed;
    /* 0x294 */ s32 launch_path;
    /* 0x298 */ s32 path_point;
    /* 0x29C */ f32 walk_speed;
    /* 0x2A0 */ u8 pad_2A0[0x4];
    /* 0x2A4 */ s32 timer_2A4;
    /* 0x2A8 */ s32 voice;
    /* 0x2AC */ s32 can_attack;
    /* 0x2B0 */ f32 hit_damage;
    /* 0x2B4 */ u8 pad_2B4[0xDC];
} PathWalkerVars;

typedef char PathWalkerVarsSizeCheck[(sizeof(PathWalkerVars) == 0x390) ? 1 : -1];

#endif /* PVARS_PATH_WALKER_H */
