#ifndef PVARS_GRULCH_H
#define PVARS_GRULCH_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum GrulchBehavior {
    GRULCH_IS_CALM = 0,
    GRULCH_IS_ALERT = 1,
    GRULCH_FIGHTS = 2,
    GRULCH_WAS_HIT = 3
};

/* Moby.state */
enum GrulchState {
    GRULCH_STANDS = 1,
    GRULCH_ROAMS = 2,
    GRULCH_IS_THROWN = 3,
    GRULCH_WATCHES = 4,
    GRULCH_RUSHES = 5,
    GRULCH_BACKS_AWAY = 6,
    GRULCH_RIDES = 8,
    GRULCH_IS_PULLED_IN = 9,
    GRULCH_NOTICES = 10,
    GRULCH_CELEBRATES = 11
};

/*
 * Class 2952 (MOBY_CLASS_GRULCH).
 * Its update: grulch_update.
 */
typedef struct GrulchVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ WanderState wander;
    /* 0x140 */ s32 frames;
    /* 0x144 */ f32 frame;
    /* 0x148 */ u8 pad_148[0x48];
    /* 0x190 */ AimTarget aim;
    /* 0x1B0 */ MoveController move;
    /* 0x2A0 */ u8 pad_2A0[0x70];
    /* 0x310 */ void *unk_310;
    /* 0x314 */ u8 pad_314[0x1C];
    /* 0x330 */ f32 fall_speed;
    /* 0x334 */ u8 pad_334[0xC];
    /* 0x340 */ f32 full_scale;
    /* 0x344 */ u8 pad_344[0x8C];
    /* 0x3D0 */ f32 hero_position[4];
    /* 0x3E0 */ f32 target_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x8];
    /* 0x3F8 */ f32 bark_period;
    /* 0x3FC */ s32 bark_delay;
    /* 0x400 */ s16 timer_400;
    /* 0x402 */ u8 pad_402[0x2];
    /* 0x404 */ s16 idle_count;
    /* 0x406 */ s16 was_hit;
    /* 0x408 */ Moby *target_408;
    /* 0x40C */ f32 speed_bonus;
    /* 0x410 */ f32 turn_velocity;
    /* 0x414 */ f32 angle;
    /* 0x418 */ s32 timer_418;
    /* 0x41C */ s32 timer_41C;
    /* 0x420 */ s32 ground_moby;
    /* 0x424 */ f32 fall_velocity;
    /* 0x428 */ s32 linked_moby;
    /* 0x42C */ s32 linked_moby_2;
    /* 0x430 */ f32 damage;
    /* 0x434 */ u8 pad_434[0x8];
    /* 0x43C */ s32 group;
    /* 0x440 */ s32 timer_440;
    /* 0x444 */ s32 push_path;
    /* 0x448 */ s32 has_hit;
    /* 0x44C */ u8 pad_44C[0x4];
    /* 0x450 */ s32 partner;
    /* 0x454 */ s32 is_calm;
    /* 0x458 */ u8 pad_458[0x8];
} GrulchVars;

typedef char GrulchVarsSizeCheck[(sizeof(GrulchVars) == 0x460) ? 1 : -1];

#endif /* PVARS_GRULCH_H */
