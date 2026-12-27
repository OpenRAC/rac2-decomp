#ifndef PVARS_FLYING_BOSS_H
#define PVARS_FLYING_BOSS_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum FlyingBossState {
    FLYING_BOSS_STARTS = 0,
    FLYING_BOSS_FIGHTS = 1,
    FLYING_BOSS_FALLS_OVER = 2,
    FLYING_BOSS_LOSES_FIRST_PART = 3,
    FLYING_BOSS_LOSES_SECOND_PART = 4,
    FLYING_BOSS_WAITS_FOR_OTHER = 5,
    FLYING_BOSS_FLIES_OFF = 6,
    FLYING_BOSS_EXPLODES = 7,
    FLYING_BOSS_IS_BROKEN = 8
};

/*
 * Class 4785.
 * Its update: flying_boss_update.
 */
typedef struct FlyingBossVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ ColorFade fade;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ f32 roll_speed;
    /* 0x68 */ s32 timer;
    /* 0x6C */ f32 rise_speed;
    /* 0x70 */ f32 exit_z;
    /* 0x74 */ s32 linked_moby;
    /* 0x78 */ f32 ground_height;
    /* 0x7C */ f32 floor_height;
    /* 0x80 */ s32 sound;
    /* 0x84 */ u8 pad_84[0xC];
} FlyingBossVars;

typedef char FlyingBossVarsSizeCheck[(sizeof(FlyingBossVars) == 0x90) ? 1 : -1];

#endif /* PVARS_FLYING_BOSS_H */
