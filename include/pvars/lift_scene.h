#ifndef PVARS_LIFT_SCENE_H
#define PVARS_LIFT_SCENE_H

#include "common.h"

/*
 * Class 4351.
 * Its update: lift_scene_update.
 */
typedef struct LiftSceneVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *searchlight;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 cuboids[4];
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ s32 group_list;
    /* 0x3C */ u8 pad_3C[0x54];
} LiftSceneVars;

typedef char LiftSceneVarsSizeCheck[(sizeof(LiftSceneVars) == 0x90) ? 1 : -1];

#endif /* PVARS_LIFT_SCENE_H */
