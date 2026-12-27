#ifndef PVARS_ORBITING_SHARD_H
#define PVARS_ORBITING_SHARD_H

#include "common.h"

/*
 * Class 4509.
 * Its update: orbiting_shard_update.
 */
typedef struct OrbitingShardVars {
    /* 0x00 */ f32 velocity[4] __attribute__((aligned(16)));
    /* 0x10 */ f32 trail[3][4] __attribute__((aligned(16)));
    /* 0x40 */ f32 radius;
    /* 0x44 */ f32 angle;
    /* 0x48 */ f32 target_radius;
    /* 0x4C */ f32 target_z;
    /* 0x50 */ f32 radius_speed;
    /* 0x54 */ f32 spin;
    /* 0x58 */ f32 z_speed;
    /* 0x5C */ f32 base_z;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 timer;                   /* frames until it flies at the hero */
    /* 0x68 */ s32 reverse;                 /* the side of the circle it turns to */
    /* 0x6C */ s32 *clock;                  /* frame number at which it also starts to fly */
    /* 0x70 */ f32 damage;
} OrbitingShardVars;

#endif /* PVARS_ORBITING_SHARD_H */
