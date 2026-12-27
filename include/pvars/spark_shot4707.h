#ifndef PVARS_SPARK_SHOT4707_H
#define PVARS_SPARK_SHOT4707_H

#include "common.h"

struct Moby;

/*
 * Class 4707.
 * Its update: spark_shot_update_l18.
 */
typedef struct SparkShot4707Vars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ struct Moby *owner; /* its own shots do not hit it */
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ f32 speed;
    /* 0x20 */ f32 damage;
    /* 0x24 */ f32 push;
    /* 0x28 */ s32 hit_kind;
    /* 0x2C */ s32 hit_strength;
    /* 0x30 */ struct Particle *particle;
    /* 0x34 */ s32 lifetime;
} SparkShot4707Vars;

/* How the trail of the shot looks (g_spark_params). */
typedef struct SparkShotTrail {
    /* 0x00 */ f32 cloud_speed[2]; /* from, to; per second */
    /* 0x08 */ f32 follow[2]; /* from, to: how much of the shot's own velocity the cloud takes */
    /* 0x10 */ s32 cloud_life;
    /* 0x14 */ s32 cloud_alpha;
    /* 0x18 */ s32 cloud_color;
    /* 0x1C */ s32 cloud_spin_speed;
    /* 0x20 */ f32 cloud_size;
    /* 0x24 */ f32 cloud_size_step;
    /* 0x28 */ f32 cloud_velocity_scale;
    /* 0x2C */ f32 cloud_up_speed;
    /* 0x30 */ f32 spark_speed;
    /* 0x34 */ s32 spark_color;
    /* 0x38 */ s32 spark_color_end;
    /* 0x3C */ s32 spark_life;
    /* 0x40 */ s32 spark_has_trail;
    /* 0x44 */ s32 spark_last;
} SparkShotTrail;

#endif /* PVARS_SPARK_SHOT4707_H */
