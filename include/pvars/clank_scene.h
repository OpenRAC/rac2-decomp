#ifndef PVARS_CLANK_SCENE_H
#define PVARS_CLANK_SCENE_H

#include "common.h"

struct Moby;

/*
 * Class 2568.
 * Its update: clank_scene_switch_update.
 */
typedef struct ClankSceneVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ s32 group_id_08;
    /* 0x0C */ s32 group_id_0C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ s32 first_target;
    /* 0x1C */ s32 second_target;
    /* 0x20 */ s32 request_key_20;
    /* 0x24 */ s32 request_key_24;
    /* 0x28 */ s32 camera;
    /* 0x2C */ struct Moby *spawned;
    /* 0x30 */ f32 phase;
    /* 0x34 */ u8 pad_34[0xC];
} ClankSceneVars;

typedef char ClankSceneVarsSizeCheck[(sizeof(ClankSceneVars) == 0x40) ? 1 : -1];

#endif /* PVARS_CLANK_SCENE_H */
