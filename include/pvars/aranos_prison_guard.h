#ifndef PVARS_ARANOS_PRISON_GUARD_H
#define PVARS_ARANOS_PRISON_GUARD_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum AranosPrisonGuardBehavior {
    PRISON_GUARD_IS_CALM = 0,
    PRISON_GUARD_IS_ALERT = 1, /* until call_delay has run out */
    PRISON_GUARD_FIGHTS = 2,
    PRISON_GUARD_WAS_HIT = 3
};

/* Moby.state */
enum AranosPrisonGuardState {
    PRISON_GUARD_STANDS = 1,
    PRISON_GUARD_WANDERS = 2,
    PRISON_GUARD_PICKS_NEXT = 3,
    PRISON_GUARD_BACKS_AWAY = 4,
    PRISON_GUARD_WANDERS_ALERT = 5,
    PRISON_GUARD_LOOKS_AROUND = 6,
    PRISON_GUARD_TURNS_AROUND = 7,
    PRISON_GUARD_NOTICES = 8,
    PRISON_GUARD_CHASES = 9,
    PRISON_GUARD_HITS = 10
};

/*
 * Class 4395.
 * Its update: guard_update_l14.
 */
typedef struct AranosPrisonGuardVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 entry; /* its row in g_areas_l14 */
    /* 0x214 */ s32 starts_inside; /* it waits without collision in state 13 */
    /* 0x218 */ s32 path;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ f32 joint_position[4];
    /* 0x230 */ u8 pad_230[0xB0];
    /* 0x2E0 */ f32 home[4];
    /* 0x2F0 */ f32 step_target[4]; /* the point near home it walks to */
    /* 0x300 */ f32 up[4];
    /* 0x310 */ s16 call_delay;
    /* 0x312 */ s16 idle_frames;
    /* 0x314 */ s16 sees_target;
    /* 0x316 */ s16 was_hit;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 side_angle; /* it goes around the target, so that a group comes from all sides */
    /* 0x320 */ f32 attack_angle;
    /* 0x324 */ f32 scale;
    /* 0x328 */ f32 angle;
    /* 0x32C */ f32 blend;
    /* 0x330 */ s32 stamp;
    /* 0x334 */ f32 chase_range; /* a new random one for each chase */
    /* 0x338 */ s16 walks_on_ship; /* gravity is not straight down, assumed */
    /* 0x33A */ s16 timer;
    /* 0x33C */ u8 pad_33C[0x4];
} AranosPrisonGuardVars;

typedef char AranosPrisonGuardVarsSizeCheck[(sizeof(AranosPrisonGuardVars) == 0x340) ? 1 : -1];

#endif /* PVARS_ARANOS_PRISON_GUARD_H */
