#ifndef PVARS_GORN_ARMED_ENEMY_H
#define PVARS_GORN_ARMED_ENEMY_H

#include "common.h"

/*
 * Class 4522.
 * Its update: gorn_armed_update.
 */
typedef struct GornArmedEnemyVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ s32 lifetime;
    /* 0x54 */ s32 unk_54;
} GornArmedEnemyVars;

#endif /* PVARS_GORN_ARMED_ENEMY_H */
