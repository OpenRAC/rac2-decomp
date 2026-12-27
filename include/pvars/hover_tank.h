#ifndef PVARS_HOVER_TANK_H
#define PVARS_HOVER_TANK_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum HoverTankBehavior {
    HOVER_TANK_IS_OFF = 0,
    HOVER_TANK_WAITS = 1,
    HOVER_TANK_PATROLS = 2,
    HOVER_TANK_PATROLS_ALERT = 3,
    HOVER_TANK_FIGHTS = 4,
    HOVER_TANK_WAS_HIT = 5
};

/* Moby.state */
enum HoverTankState {
    HOVER_TANK_STANDS = 1,
    HOVER_TANK_MOVES_TO_PATH = 2,
    HOVER_TANK_FOLLOWS_PATH = 3,
    HOVER_TANK_MOVES_TO_NEAREST_POINT = 4,
    HOVER_TANK_IS_HIT = 5,
    HOVER_TANK_EXPLODES = 6
};

/*
 * Class 3260 (MOBY_CLASS_MEGACORP_HOVER_TANK).
 * Its update: hover_tank_update.
 */
typedef struct HoverTankVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ BreakableParts parts;
    /* 0x174 */ u8 pad_174[0xC];
    /* 0x180 */ HitReaction reaction;
    /* 0x230 */ JointTurn joint0_turn;
    /* 0x2B0 */ JointTurn joint1_turn;
    /* 0x330 */ f32 last_position[4];
    /* 0x340 */ f32 roll;
    /* 0x344 */ f32 pitch;
    /* 0x348 */ u8 pad_348[0x8];
    /* 0x350 */ s32 path_index;
    /* 0x354 */ s32 state_flag;
    /* 0x358 */ f32 wobble_phase;
    /* 0x35C */ f32 wobble_turn;
    /* 0x360 */ f32 bob_phase;
    /* 0x364 */ f32 bob_offset;
    /* 0x368 */ u8 timer_368;
    /* 0x369 */ u8 alert_level;
    /* 0x36A */ u16 alert_delay;
    /* 0x36C */ s32 path;
    /* 0x370 */ u8 pad_370[0x4];
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 default_state_flag;
    /* 0x37C */ s32 unk_37C;
    /* 0x380 */ s32 is_destroyed;
    /* 0x384 */ f32 distance;
    /* 0x388 */ u8 pad_388[0xA8];
} HoverTankVars;

typedef char HoverTankVarsSizeCheck[(sizeof(HoverTankVars) == 0x430) ? 1 : -1];

#endif /* PVARS_HOVER_TANK_H */
