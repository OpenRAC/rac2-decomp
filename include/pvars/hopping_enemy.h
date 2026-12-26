#ifndef PVARS_HOPPING_ENEMY_H
#define PVARS_HOPPING_ENEMY_H

#include "structs/moby_blocks.h"

/* Moby.behavior: what it wants; Moby.state is what it does for that. */
enum HoppingEnemyBehavior {
    HOPPING_ENEMY_IS_CALM = 0,
    HOPPING_ENEMY_IS_ALERT = 1,
    HOPPING_ENEMY_FIGHTS = 2,
    HOPPING_ENEMY_IS_HIT = 3
};

/* Moby.state */
enum HoppingEnemyState {
    HOPPING_ENEMY_STANDS = 1,
    HOPPING_ENEMY_STROLLS = 2,
    HOPPING_ENEMY_CHOOSES = 3,
    HOPPING_ENEMY_BACKS_OFF = 4, /* the hero is too close */
    HOPPING_ENEMY_HOPS_AWAY = 5, /* to a place near its home */
    HOPPING_ENEMY_LOOKS = 6,
    HOPPING_ENEMY_LOOKS_LONGER = 7,
    HOPPING_ENEMY_NOTICES = 8,
    HOPPING_ENEMY_CHASES = 9,
    HOPPING_ENEMY_BITES = 10,
    HOPPING_ENEMY_EXPLODES = 12,
    HOPPING_ENEMY_KNOCKED = 14
};

/* The hopping enemy of class 4587, on Todano: hopping_enemy_update, hopping_enemy_init_react. */

typedef struct HoppingEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 unk_210[0x20];
    /* 0x230 */ s32 area; /* it lives in this cuboid, -1: it removes itself */
    /* 0x234 */ s32 stays_in_path;
    /* 0x238 */ s32 area_path; /* -1: none */
    /* 0x23C */ u8 unk_23C[0x44];
    /* 0x280 */ JointTurn head_turn;
    /* 0x300 */ f32 home[4];
    /* 0x310 */ f32 goal[4];
    /* 0x320 */ f32 up[4]; /* away from the ground of the small planet */
    /* 0x330 */ s16 alert_timer;
    /* 0x332 */ s16 idle_timer;
    /* 0x334 */ s16 sees_hero;
    /* 0x336 */ s16 is_alert; /* another one of its group has seen the hero */
    /* 0x338 */ u8 unk_338[0x4];
    /* 0x33C */ f32 side; /* which way it gives room to the others (assumed) */
    /* 0x340 */ f32 hero_yaw;
    /* 0x344 */ f32 size; /* random, from 1 to 1.333 */
    /* 0x348 */ f32 phase;
    /* 0x34C */ u8 unk_34C[0x8];
    /* 0x354 */ f32 hop_distance;
    /* 0x358 */ s16 on_sphere;
    /* 0x35A */ s16 react_timer;
    /* 0x35C */ u8 pad_35C[0x4];
} HoppingEnemyVars;

typedef char HoppingEnemyVarsSizeCheck[(sizeof(HoppingEnemyVars) == 0x360) ? 1 : -1];

#endif /* PVARS_HOPPING_ENEMY_H */
