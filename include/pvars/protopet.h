#ifndef PVARS_PROTOPET_H
#define PVARS_PROTOPET_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.state */
enum ProtopetState {
    PROTOPET_WAITS_FOR_LAUNCH = 2,
    PROTOPET_IS_LAUNCHED = 3,
    PROTOPET_STANDS = 6,
    PROTOPET_LANDS = 7,
    PROTOPET_GESTURES = 8,
    PROTOPET_MULTIPLIES = 9,
    PROTOPET_BITES = 10,
    PROTOPET_CHASES_PET = 11,
    PROTOPET_CHASES = 12,
    PROTOPET_FOLLOWS_ROUTE = 13,
    PROTOPET_FOLLOWS_PATH = 14,
    PROTOPET_IS_THROWN = 15,
    PROTOPET_TURNS = 16,
    PROTOPET_IS_HIT = 17,
    PROTOPET_IS_CAUGHT = 18
};

/*
 * Class 2921 (MOBY_CLASS_PROTOPET).
 * Its update: protopet_update.
 */
typedef struct ProtopetVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 home[4];
    /* 0x220 */ f32 home_rotation[4];
    /* 0x230 */ f32 point[4];
    /* 0x240 */ s32 aim_target;
    /* 0x244 */ f32 range;
    /* 0x248 */ s32 sees_target;
    /* 0x24C */ f32 turn_speed;
    /* 0x250 */ s32 call_delay;
    /* 0x254 */ u8 pad_254[0x4];
    /* 0x258 */ struct Moby *linked_pet;
    /* 0x25C */ void *group;
    /* 0x260 */ s32 configuration;
    /* 0x264 */ f32 step_speed;
    /* 0x268 */ f32 full_scale;
    /* 0x26C */ s32 route_26C;
    /* 0x270 */ s32 cuboid_index;
    /* 0x274 */ f32 walk_speed;
    /* 0x278 */ s32 route_278;
    /* 0x27C */ s32 group_id;
    /* 0x280 */ s32 linked_moby;
    /* 0x284 */ u8 pad_284[0xC];
    /* 0x290 */ s16 is_running;
    /* 0x292 */ u16 remaining;
    /* 0x294 */ s16 bite_count;
    /* 0x296 */ s16 mode;
    /* 0x298 */ s16 spawn_count;
    /* 0x29A */ s16 path_point;
    /* 0x29C */ s16 reverse;
    /* 0x29E */ s16 wait_frames;
    /* 0x2A0 */ f32 lowest_z;
    /* 0x2A4 */ s16 hops_left;
    /* 0x2A6 */ s16 can_hop;
    /* 0x2A8 */ u8 pad_2A8[0x8];
    /* 0x2B0 */ JointTurn turn;
} ProtopetVars;

typedef char ProtopetVarsSizeCheck[(sizeof(ProtopetVars) == 0x330) ? 1 : -1];

#endif /* PVARS_PROTOPET_H */
