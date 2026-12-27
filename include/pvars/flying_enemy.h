#ifndef PVARS_FLYING_ENEMY_H
#define PVARS_FLYING_ENEMY_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum FlyingEnemyState {
    FLYING_ENEMY_STARTS = 1,
    FLYING_ENEMY_PATROLS = 2,
    FLYING_ENEMY_FOLLOWS_HERO = 3,
    FLYING_ENEMY_SHOOTS = 4,
    FLYING_ENEMY_IS_HIT = 5,
    FLYING_ENEMY_IS_OFF = 6, /* until the ship is near */
    FLYING_ENEMY_FLIES_BESIDE_HERO = 7,
    FLYING_ENEMY_APPEARS = 8, /* near the hero */
    FLYING_ENEMY_COMES_BACK = 9 /* to its height above the planet */
};

/* Moby.behavior */
enum FlyingEnemyBehavior {
    FLYING_ENEMY_IS_CALM = 0,
    FLYING_ENEMY_IS_ALERT = 1, /* until attack_delay has run out */
    FLYING_ENEMY_FIGHTS = 2,
    FLYING_ENEMY_WAS_HIT = 3
};

/*
 * Class 3805.
 * Its update: flying_enemy_update_l22.
 */
typedef struct FlyingEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x1];
    /* 0x211 */ u8 unk_211;
    /* 0x212 */ u8 pad_212[0x46];
    /* 0x258 */ s32 attack_delay;
    /* 0x25C */ u8 pad_25C[0x10];
    /* 0x26C */ f32 rotor_angle;
    /* 0x270 */ u8 pad_270[0x10];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 mode;
    /* 0x288 */ s32 ship_mode;
    /* 0x28C */ s32 has_crashed;
    /* 0x290 */ f32 up[4];
    /* 0x2A0 */ f32 target[4];
    /* 0x2B0 */ void *hero_rotation;
    /* 0x2B4 */ f32 flank_distance;
    /* 0x2B8 */ u8 pad_2B8[0x8];
} FlyingEnemyVars;

typedef char FlyingEnemyVarsSizeCheck[(sizeof(FlyingEnemyVars) == 0x2C0) ? 1 : -1];

#endif /* PVARS_FLYING_ENEMY_H */
