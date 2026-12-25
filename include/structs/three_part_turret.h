#ifndef STRUCTS_THREE_PART_TURRET_H
#define STRUCTS_THREE_PART_TURRET_H

#include "structs/moby.h"

/* How it takes a hit (moby_apply_damage_to_object and moby_dispatch_action_by_kind). */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 state; /* the one a hit puts it in */
    /* 0x11 */ u8 unk_11; /* 0x11, 0x12, 0x16 and 0x17: animations (assumed) */
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[3];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ s32 behavior; /* the one that goes with state */
    /* 0x4C */ u8 unk_4C[0x20];
    /* 0x6C */ s8 unk_6C[4];
    /* 0x70 */ s16 attacker; /* number of the moby that hit it, -1: none */
    /* 0x72 */ s8 unk_72;
    /* 0x73 */ s8 unk_73;
    /* 0x74 */ u8 unk_74[0x1C];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 unk_98[0x18];
} HitReaction;

/* How it walks. */
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10; /* 65 degrees */
    /* 0x14 */ u8 unk_14[0x18];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30; /* 30 degrees */
    /* 0x34 */ u8 unk_34[0xBC];
} WalkSettings;

/*
 * The own data of the enemy that three_part_turret_update runs: it hovers on three spinning rotors, drops to the ground
 * and then walks to the hero and strikes him.
 */
typedef struct {
    /* 0x000 */ u8 unk_000[0x18];
    /* 0x018 */ WalkSettings *walk; /* its own, below */
    /* 0x01C */ u8 unk_01C[0xC];
    /* 0x028 */ u8 center_joint; /* the joint shots aim at (assumed) */
    /* 0x029 */ u8 unk_029[0x27];
    /* 0x050 */ u8 color_fade[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ WalkSettings walk_settings;
    /* 0x200 */ f32 unk_200[4]; /* where it was placed */
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 unk_214[8];
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 unk_224[0xC];
    /* 0x230 */ s32 near_area; /* a path of the level, -1: near_distance is used */
    /* 0x234 */ s32 far_area;
    /* 0x238 */ f32 near_distance;
    /* 0x23C */ f32 far_distance;
    /* 0x240 */ s16 timer;
    /* 0x242 */ s16 timer_2;
    /* 0x244 */ s16 hero_zone; /* HERO_* */
    /* 0x246 */ s16 is_alerted;
    /* 0x248 */ Moby *hero;
    /* 0x24C */ s32 starts_hovering; /* set by the level (assumed) */
    /* 0x250 */ f32 height_speed;
    /* 0x254 */ f32 walk_angle; /* the level gives it in degrees; passed on when it walks to the hero */
    /* 0x258 */ s32 landing_place; /* a record of the level it flies to first, -1: none */
    /* 0x25C */ f32 yaw_speed;
    /* 0x260 */ f32 tilt_speed;
    /* 0x264 */ s32 may_attack;
    /* 0x268 */ f32 sway_phase;
    /* 0x26C */ f32 sway_turn;
    /* 0x270 */ Moby *rotors[3];
    /* 0x27C */ f32 rotor_angle;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 unk_284[8];
    /* 0x28C */ s32 ticks; /* frames that it took to come down */
    /* 0x290 */ s32 voice; /* of the rotors' sound, -1: none */
    /* 0x294 */ s32 rotors_stand_still;
    /* 0x298 */ s32 has_called_group; /* it is done once, for being high above the ground */
    /* 0x29C */ f32 damage;
    /* 0x2A0 */ u8 unk_2A0[0xB0];
    /* 0x350 */ f32 landing[4]; /* what it flies to */
    /* 0x360 */ f32 center[4]; /* joints 3, 4 and 5 */
    /* 0x370 */ f32 joint_4[4];
    /* 0x380 */ f32 joint_5[4];
    /* 0x390 */ f32 joint_6_tip[4];
    /* 0x3A0 */ u8 unk_3A0[0x200];
    /* 0x5A0 */ f32 start_position[4];
} TurretVars;

/* TurretVars.hero_zone: how near the hero is. */
enum HeroZone { HERO_AWAY = 0, HERO_FAR = 1, HERO_NEAR = 2 };

/* Moby.state. What each is for comes from three_part_turret_update; the names are ours (assumed). */
enum TurretState {
    TURRET_WAITS = 1,
    TURRET_IDLES = 2,
    TURRET_HOVERS = 3,
    TURRET_FALLS = 4,
    TURRET_DROPS = 5,
    TURRET_STATE_6 = 6, /* nothing sets it here */
    TURRET_COMES_DOWN = 7,
    TURRET_LANDS = 8,
    TURRET_RESTS = 9,
    TURRET_FLIES_IN = 10,
    TURRET_WAKES = 11,
    TURRET_WALKS = 12,
    TURRET_STRIKES = 13,
    TURRET_AFTER_HIT = 14, /* the strike hit the hero (assumed) */
    TURRET_HURT = 15
};

/* Moby.behavior: what it is up to, which decides when the state changes. */
enum TurretBehavior {
    TURRET_BEHAVIOR_WAIT = 0,
    TURRET_BEHAVIOR_FLY_IN = 1,
    TURRET_BEHAVIOR_HOVER = 2,
    TURRET_BEHAVIOR_REST = 3,
    TURRET_BEHAVIOR_ATTACK = 4,
    TURRET_BEHAVIOR_HURT = 5
};

#endif /* STRUCTS_THREE_PART_TURRET_H */
