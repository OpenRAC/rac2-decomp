#ifndef PVARS_CHICKENBOT_H
#define PVARS_CHICKENBOT_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum ChickenbotBehavior {
    CHICKENBOT_IS_CALM = 0,
    CHICKENBOT_IS_ALERT = 1, /* until call_delay has run out */
    CHICKENBOT_FIGHTS = 2,
    CHICKENBOT_WAS_HIT = 3
};

/* Moby.state */
enum ChickenbotState {
    CHICKENBOT_STANDS = 1,
    CHICKENBOT_WANDERS = 2,
    CHICKENBOT_PICKS_NEXT = 3,
    CHICKENBOT_BACKS_AWAY = 4,
    CHICKENBOT_WANDERS_ALERT = 5,
    CHICKENBOT_LOOKS_AROUND = 6,
    CHICKENBOT_TURNS_AROUND = 7,
    CHICKENBOT_NOTICES = 8,
    CHICKENBOT_CHASES = 9,
    CHICKENBOT_HITS = 10
};

/*
 * Class 2638 (MOBY_CLASS_MEGACORP_CHICKENBOT).
 * Its update: chickenbot_state_machine_update.
 */
typedef struct ChickenbotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 aim_target;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s32 path;
    /* 0x21C */ u8 pad_21C[0xC4];
    /* 0x2E0 */ f32 path_pos[4];
    /* 0x2F0 */ f32 target[4];
    /* 0x300 */ f32 up[4];
    /* 0x310 */ s16 alert_time;
    /* 0x312 */ s16 stand_time;
    /* 0x314 */ s16 sees_target;
    /* 0x316 */ s16 is_alerted;
    /* 0x318 */ u8 pad_318[0x4];
    /* 0x31C */ f32 weave_angle;
    /* 0x320 */ f32 goal_yaw;
    /* 0x324 */ f32 body_scale;
    /* 0x328 */ f32 angle;
    /* 0x32C */ f32 glow_pulse;
    /* 0x330 */ s32 pulse_frame;
    /* 0x334 */ f32 wait_distance;
    /* 0x338 */ s16 on_planet;
    /* 0x33A */ s16 timer;
    /* 0x33C */ u8 pad_33C[0x4];
} ChickenbotVars;

typedef char ChickenbotVarsSizeCheck[(sizeof(ChickenbotVars) == 0x340) ? 1 : -1];

#endif /* PVARS_CHICKENBOT_H */
