#ifndef PVARS_SNIVELAK_AIMING_AND_DEBRIS_H
#define PVARS_SNIVELAK_AIMING_AND_DEBRIS_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum SnivelakAimingAndDebrisBehavior {
    SNIVELAK_CRAFT_IS_CALM = 0,
    SNIVELAK_CRAFT_IS_ALERT = 1, /* until call_delay has run out */
    SNIVELAK_CRAFT_FIGHTS = 2,
    SNIVELAK_CRAFT_WAS_HIT = 3
};

/* Moby.state */
enum SnivelakAimingAndDebrisState {
    SNIVELAK_CRAFT_FOLLOWS_PATH = 3,
    SNIVELAK_CRAFT_RISES = 4,
    SNIVELAK_CRAFT_HOVERS_AND_AIMS = 5,
    SNIVELAK_CRAFT_FLIES_TO_FIRST_ZONE = 6,
    SNIVELAK_CRAFT_FLIES_TO_SECOND_ZONE = 7
};

/*
 * Class 3771.
 * Its update: UpdateSnivelakAimingAndDebris.
 */
typedef struct SnivelakAimingAndDebrisVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ Manipulator joint7_part;
    /* 0x250 */ s32 aim_target;
    /* 0x254 */ f32 attack_range;
    /* 0x258 */ s32 call_delay;
    /* 0x25C */ s16 idle_frames;
    /* 0x25E */ s16 timer;
    /* 0x260 */ s32 sees_target;
    /* 0x264 */ s32 has_timer;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ f32 part_heading;
    /* 0x270 */ f32 pitch_velocity;
    /* 0x274 */ struct Moby *created;
    /* 0x278 */ f32 bob_offset;
    /* 0x27C */ u8 pad_27C[0x8];
    /* 0x284 */ f32 bob_phase;
    /* 0x288 */ s32 first_part_lost;
    /* 0x28C */ f32 highest_z;
    /* 0x290 */ f32 rise_velocity;
    /* 0x294 */ s32 path;
    /* 0x298 */ s32 first_zone;
    /* 0x29C */ s32 second_zone;
    /* 0x2A0 */ f32 speed_b;
    /* 0x2A4 */ s32 path_point;
    /* 0x2A8 */ s32 second_part_lost;
    /* 0x2AC */ s32 third_part_lost;
    /* 0x2B0 */ s32 aim_target_2;
    /* 0x2B4 */ s32 sees_target_2;
    /* 0x2B8 */ s32 frames;
    /* 0x2BC */ u8 pad_2BC[0x4];
} SnivelakAimingAndDebrisVars;

typedef char SnivelakAimingAndDebrisVarsSizeCheck[(sizeof(SnivelakAimingAndDebrisVars) == 0x2C0) ? 1 : -1];

#endif /* PVARS_SNIVELAK_AIMING_AND_DEBRIS_H */
