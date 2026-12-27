#ifndef PVARS_HOVER_ENEMY_H
#define PVARS_HOVER_ENEMY_H

#include "structs/moby_blocks.h"

/* Moby.behavior: what it wants; Moby.state is what it does for that. */
enum HoverEnemyBehavior {
    HOVER_ENEMY_IS_CALM = 0,
    HOVER_ENEMY_WAITS_HIGH = 1, /* it drops when it sees the hero */
    HOVER_ENEMY_IS_ALERT = 2, /* until walk_timer has run out */
    HOVER_ENEMY_FIGHTS = 3,
    HOVER_ENEMY_IS_HIT = 4
};

/* Moby.state */
enum HoverEnemyState {
    HOVER_ENEMY_STANDS = 2,
    HOVER_ENEMY_AIMS = 3,
    HOVER_ENEMY_STARTS_FALL = 4,
    HOVER_ENEMY_FALLS = 5,
    HOVER_ENEMY_LANDS = 6,
    HOVER_ENEMY_TURNS = 7,
    HOVER_ENEMY_SEARCHES = 8,
    HOVER_ENEMY_NOTICES = 9,
    HOVER_ENEMY_SHOOTS = 10, /* on the ground */
    HOVER_ENEMY_CLAWS = 11,
    HOVER_ENEMY_COMES_DOWN = 12,
    HOVER_ENEMY_DROPS = 13,
    HOVER_ENEMY_MOVES_UP_OR_DOWN = 14, /* to hover_place */
    HOVER_ENEMY_FLIES_IN = 15, /* along launch_path */
    HOVER_ENEMY_SHOOTS_IN_AIR = 16
};

/* The hovering enemy of class 2484, which attacks in groups: hover_enemy_update, and its copy for the levels, hover_enemy_update_l00. */

typedef struct HoverEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ AimTarget aim;
    /* 0x040 */ TargetInfo info;
    /* 0x070 */ u8 flash_2[0x10];
    /* 0x080 */ HitReaction reaction;
    /* 0x130 */ MoveController move;
    /* 0x220 */ f32 home[4];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 pad_234[0x8];
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ u8 light_r;
    /* 0x251 */ u8 light_g;
    /* 0x252 */ u8 light_b;
    /* 0x253 */ u8 pad_253[0x1D];
    /* 0x270 */ s32 area_path;
    /* 0x274 */ u8 pad_274[0xC];
    /* 0x280 */ s16 walk_timer;
    /* 0x282 */ u8 attack_delay[0x4];
    /* 0x286 */ s16 sees_target;
    /* 0x288 */ u8 unk_288[0x4];
    /* 0x28C */ s32 keeps_aiming; /* (assumed) */
    /* 0x290 */ f32 height_velocity;
    /* 0x294 */ f32 turn_angle;
    /* 0x298 */ u8 pad_298[0x4];
    /* 0x29C */ f32 turn_velocity;
    /* 0x2A0 */ f32 tilt_velocity;
    /* 0x2A4 */ s32 is_alert;
    /* 0x2A8 */ f32 aim_pitch;
    /* 0x2AC */ f32 aim_yaw;
    /* 0x2B0 */ u8 pad_2B0[0xC];
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ s32 air_frames; /* since it took off */
    /* 0x2C4 */ s32 hover_sound; /* its voice in the sound state, -1: none */
    /* 0x2C8 */ s32 claw_hits; /* its claws hurt in this part of the animation (assumed) */
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ s32 alert_delay;
    /* 0x2D4 */ u8 pad_2D4[0x4];
    /* 0x2D8 */ s32 sound_delay;
    /* 0x2DC */ f32 fight_height; /* it stops here on its way down, -1: it lands */
    /* 0x2E0 */ s32 waits_for_wake;
    /* 0x2E4 */ u8 pad_2E4[0x4];
    /* 0x2E8 */ s32 min_height;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ f32 ground_ray[4];
    /* 0x300 */ f32 joint_0[4]; /* places of its joints */
    /* 0x310 */ f32 joint_1[4];
    /* 0x320 */ f32 joint_2[4];
    /* 0x330 */ f32 muzzle[4];
    /* 0x340 */ f32 last_position[4];
    /* 0x350 */ s32 takes_turns; /* one of its group leads, and hands that on after three volleys */
    /* 0x354 */ s32 volleys;
    /* 0x358 */ u8 unk_358[0x4];
    /* 0x35C */ s32 start_area; /* it starts when the hero is in this cuboid */
    /* 0x360 */ f32 hover_place[4];
    /* 0x370 */ s32 launch_path;
    /* 0x374 */ f32 path_position;
    /* 0x378 */ f32 path_velocity;
    /* 0x37C */ s32 launched;
    /* 0x380 */ JointTurn head_turn;
    /* 0x400 */ s32 sight_area;
} HoverEnemyVars;

typedef char HoverEnemyVarsSizeCheck[(sizeof(HoverEnemyVars) == 0x410) ? 1 : -1];

#endif /* PVARS_HOVER_ENEMY_H */
