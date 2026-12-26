#ifndef PVARS_KEYED_GROUP_H
#define PVARS_KEYED_GROUP_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2841.
 * Its update: keyed_group_update.
 */
typedef struct KeyedGroupVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 timer;
    /* 0x16 */ s16 key_index;
    /* 0x18 */ s32 key;
    /* 0x1C */ s32 key_red;
    /* 0x20 */ s32 key_green;
    /* 0x24 */ s32 key_blue;
    /* 0x28 */ struct Moby *child_28;
    /* 0x2C */ struct Moby *child_2C;
    /* 0x30 */ void *linked;
    /* 0x34 */ s32 wrap_count;
    /* 0x38 */ s32 next_key;
    /* 0x3C */ void *member;
    /* 0x40 */ s16 red_a;
    /* 0x42 */ s16 green_bits_42;
    /* 0x44 */ s16 blue_a;
    /* 0x46 */ s16 red_b;
    /* 0x48 */ s16 green_bits_48;
    /* 0x4A */ s16 blue_b;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 first_position[4];
    /* 0x60 */ f32 second_position[4];
} KeyedGroupVars;

typedef char KeyedGroupVarsSizeCheck[(sizeof(KeyedGroupVars) == 0x70) ? 1 : -1];

#endif /* PVARS_KEYED_GROUP_H */
