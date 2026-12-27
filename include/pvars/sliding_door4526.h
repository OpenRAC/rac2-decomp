#ifndef PVARS_SLIDING_DOOR4526_H
#define PVARS_SLIDING_DOOR4526_H

#include "common.h"

/*
 * Classes 4526, 4527, 4531, 4532.
 * Its update: sliding_door_update_l18.
 */
typedef struct SlidingDoor4526Vars {
    /* 0x00 */ s32 cuboids[4];
    /* 0x10 */ s32 moby_groups[4];
    /* 0x20 */ s16 cuboid_opens[4];
    /* 0x28 */ s16 group_opens[4];
    /* 0x30 */ f32 direction[4];
    /* 0x40 */ f32 home[4];
    /* 0x50 */ f32 step[4];
    /* 0x60 */ f32 distance;
    /* 0x64 */ f32 speed;
    /* 0x68 */ s32 frames_open;
    /* 0x6C */ s32 total_frames;
    /* 0x70 */ s32 linked_moby;
    /* 0x74 */ s32 is_open;
    /* 0x78 */ u8 pad_78[0x8];
} SlidingDoor4526Vars;

typedef char SlidingDoor4526VarsSizeCheck[(sizeof(SlidingDoor4526Vars) == 0x80) ? 1 : -1];

#endif /* PVARS_SLIDING_DOOR4526_H */
