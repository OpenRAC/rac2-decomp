#ifndef PVARS_PROJECTILE3_H
#define PVARS_PROJECTILE3_H

#include "common.h"

/*
 * Classes 2843, 2906.
 * Its update: projectile_update_l02.
 */
typedef struct Projectile3Vars {
    /* 0x00 */ f32 velocity_x;
    /* 0x04 */ f32 velocity_y;
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 trail_points[4];
    /* 0x20 */ f32 last_trail_points[4];
    /* 0x30 */ f32 points[3][4];
    /* 0x60 */ f32 fade;
    /* 0x64 */ f32 approach_rate;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 damage;
    /* 0x70 */ s32 life;
    /* 0x74 */ u8 side;
    /* 0x75 */ u8 count_min;
    /* 0x76 */ u8 count_max;
    /* 0x77 */ u8 interval;
    /* 0x78 */ u8 start_interval;
    /* 0x79 */ u8 trail_delay;
    /* 0x7A */ u8 spark_delay;
    /* 0x7B */ u8 pad_7B[0x1];
    /* 0x7C */ s32 sound_id;
} Projectile3Vars;

#endif /* PVARS_PROJECTILE3_H */
