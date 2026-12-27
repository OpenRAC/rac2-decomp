#ifndef PVARS_NOTAK_PATH_GUNNER_H
#define PVARS_NOTAK_PATH_GUNNER_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum NotakPathGunnerState {
    PATH_GUNNER_MOVES_TO_PATH = 2,
    PATH_GUNNER_FOLLOWS_PATH = 3,
    PATH_GUNNER_FOLLOWS_PATH_IN_AREA = 4,
    PATH_GUNNER_LEAVES_PATH = 5,
    PATH_GUNNER_HOVERS_IN_AREA = 6,
    PATH_GUNNER_EXPLODES = 8
};

/*
 * Class 3015.
 * Its update: path_gunner_update.
 */
typedef struct NotakPathGunnerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ BreakableParts parts;
    /* 0x124 */ u8 pad_124[0x6C];
    /* 0x190 */ AimTarget aim;
    /* 0x1B0 */ u8 pad_1B0[0x10];
    /* 0x1C0 */ f32 point[4];
    /* 0x1D0 */ u8 pad_1D0[0x30];
    /* 0x200 */ void *attacker;
    /* 0x204 */ s32 aim_kind;
    /* 0x208 */ u8 pad_208[0x8];
    /* 0x210 */ f32 path_goal[4];
    /* 0x220 */ f32 goal[4];
    /* 0x230 */ f32 movement[4];
    /* 0x240 */ s32 timer_240;
    /* 0x244 */ u8 pad_244[0x4];
    /* 0x248 */ s32 timer;
    /* 0x24C */ s32 attack_delay;
    /* 0x250 */ s32 slow_timer;
    /* 0x254 */ s32 sound;
    /* 0x258 */ s32 start_behavior;
    /* 0x25C */ f32 turn_velocity;
    /* 0x260 */ s32 patrol_path;
    /* 0x264 */ s32 chase_path;
    /* 0x268 */ s32 cuboid_index;
    /* 0x26C */ s32 desired;
    /* 0x270 */ s32 path;
    /* 0x274 */ s32 current_path;
    /* 0x278 */ s32 stuck_frames;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ f32 bob_a;
    /* 0x284 */ f32 bob_b;
    /* 0x288 */ f32 wobble_x;
    /* 0x28C */ f32 wobble_y;
    /* 0x290 */ f32 speed;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ f32 normal_speed;
    /* 0x29C */ f32 max_side_offset;
    /* 0x2A0 */ s32 cuboid;
    /* 0x2A4 */ u8 pad_2A4[0x4];
    /* 0x2A8 */ f32 shot_speed;
    /* 0x2AC */ f32 shot_count;
    /* 0x2B0 */ JointTurn joint1_turn;
    /* 0x330 */ u8 pad_330[0x4];
    /* 0x334 */ s32 holds_position;
    /* 0x338 */ f32 blast_scale;
    /* 0x33C */ s32 unk_33C;
} NotakPathGunnerVars;

typedef char NotakPathGunnerVarsSizeCheck[(sizeof(NotakPathGunnerVars) == 0x340) ? 1 : -1];

#endif /* PVARS_NOTAK_PATH_GUNNER_H */
