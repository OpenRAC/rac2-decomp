#ifndef PVARS_LINKED_PLATFORM_H
#define PVARS_LINKED_PLATFORM_H

#include "common.h"

/*
 * Class 3126.
 * Its update: UpdateLinkedPlatformController.
 */
typedef struct LinkedPlatformVars {
    /* 0x00 */ s32 flag_to_mark;
    /* 0x04 */ s32 done_flag;
    /* 0x08 */ s32 start_flag;
    /* 0x0C */ f32 progress;
    /* 0x10 */ s32 is_started;
    /* 0x14 */ s32 frames;
    /* 0x18 */ s32 duration_18;
    /* 0x1C */ s32 next_state;
    /* 0x20 */ s32 scene;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 cuboid_index_28;
    /* 0x2C */ s32 cuboid_index_2C;
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ s32 stage;
    /* 0x40 */ u8 pad_40[0x8];
    /* 0x48 */ s32 watched_moby;
    /* 0x4C */ s32 second_watched_moby;
    /* 0x50 */ s32 group_50;
    /* 0x54 */ s32 group_54;
    /* 0x58 */ s32 first_actor;
    /* 0x5C */ s32 second_actor;
    /* 0x60 */ s32 cuboid_index_60;
    /* 0x64 */ s32 first_part;
    /* 0x68 */ s32 second_part;
    /* 0x6C */ s32 lift_moby;
    /* 0x70 */ s32 raised_moby;
    /* 0x74 */ f32 raised_start_z;
    /* 0x78 */ s32 duration_78;
    /* 0x7C */ s32 is_done;
    /* 0x80 */ s32 request_key;
    /* 0x84 */ s32 scene_part;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ s32 was_started;
} LinkedPlatformVars;

typedef char LinkedPlatformVarsSizeCheck[(sizeof(LinkedPlatformVars) == 0x90) ? 1 : -1];

#endif /* PVARS_LINKED_PLATFORM_H */
