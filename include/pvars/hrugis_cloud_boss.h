#ifndef PVARS_HRUGIS_CLOUD_BOSS_H
#define PVARS_HRUGIS_CLOUD_BOSS_H

#include "structs/moby_blocks.h"


struct Moby;

/*
 * Class 3973.
 * Its update: hrugis_boss_update.
 */
typedef struct HrugisCloudBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ f32 segment_start[4];
    /* 0x270 */ f32 segment_end[4];
    /* 0x280 */ f32 previous[4];
    /* 0x290 */ f32 point[4];
    /* 0x2A0 */ s32 shots[4];
    /* 0x2B0 */ s32 target_sphere;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ f32 home_height;
    /* 0x2BC */ f32 bob_angle;
    /* 0x2C0 */ struct Moby *list_2C0;
    /* 0x2C4 */ struct Moby *list_2C4;
    /* 0x2C8 */ struct Moby *childpos;
    /* 0x2CC */ f32 turn_rate;
    /* 0x2D0 */ f32 bob_rate;
    /* 0x2D4 */ f32 curve_angle;
    /* 0x2D8 */ f32 turn_speed;
    /* 0x2DC */ s32 timer;
    /* 0x2E0 */ f32 curve_fraction;
    /* 0x2E4 */ s32 fire_delay;
    /* 0x2E8 */ u8 pad_2E8[0x8];
    /* 0x2F0 */ Manipulator part_2F0;
    /* 0x330 */ Manipulator part_330;
    /* 0x370 */ Manipulator part_370;
    /* 0x3B0 */ Manipulator part_3B0;
} HrugisCloudBossVars;

typedef char HrugisCloudBossVarsSizeCheck[(sizeof(HrugisCloudBossVars) == 0x3F0) ? 1 : -1];

#endif /* PVARS_HRUGIS_CLOUD_BOSS_H */
