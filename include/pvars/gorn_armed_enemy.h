#ifndef PVARS_GORN_ARMED_ENEMY_H
#define PVARS_GORN_ARMED_ENEMY_H

#include "common.h"

/*
 * Class 4522.
 * Its update: gorn_armed_update.
 */
typedef struct GornArmedEnemyVars {
    /* 0x00 */ f32 start[4];
    /* 0x10 */ f32 end[4];
    /* 0x20 */ f32 control_1[4];
    /* 0x30 */ f32 control_2[4];
    /* 0x40 */ f32 control_3[4];
    /* 0x50 */ s32 lifetime;
    /* 0x54 */ s32 fire_delay;
} GornArmedEnemyVars;

#endif /* PVARS_GORN_ARMED_ENEMY_H */
