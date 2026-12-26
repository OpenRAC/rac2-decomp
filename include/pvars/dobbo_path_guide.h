#ifndef PVARS_DOBBO_PATH_GUIDE_H
#define PVARS_DOBBO_PATH_GUIDE_H

#include "structs/moby_blocks.h"

/*
 * Class 3610.
 * Its update: path_guide_update.
 */
typedef struct DobboPathGuideVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x40];
    /* 0x060 */ MoveController move;
    /* 0x150 */ u8 pad_150[0x100];
    /* 0x250 */ f32 look_target[4];
    /* 0x260 */ s32 guide_path;
    /* 0x264 */ f32 speed;
    /* 0x268 */ f32 distance;
    /* 0x26C */ void *path;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ s32 light;
    /* 0x278 */ f32 radius;
    /* 0x27C */ f32 red;
    /* 0x280 */ f32 green;
    /* 0x284 */ f32 blue;
    /* 0x288 */ f32 light_radius;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ s32 timer_290;
    /* 0x294 */ s32 timer_294;
    /* 0x298 */ s32 timer_298;
    /* 0x29C */ f32 smooth_speed;
} DobboPathGuideVars;

typedef char DobboPathGuideVarsSizeCheck[(sizeof(DobboPathGuideVars) == 0x2A0) ? 1 : -1];

#endif /* PVARS_DOBBO_PATH_GUIDE_H */
