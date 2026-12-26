#ifndef PVARS_KEYED_GROUP_H
#define PVARS_KEYED_GROUP_H

#include "common.h"

struct Moby;

/*
 * Class 2841.
 * Its update: keyed_group_update.
 */
typedef struct KeyedGroupVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 timer;
    /* 0x16 */ s16 key_index;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ struct Moby *child_28;
    /* 0x2C */ struct Moby *child_2C;
    /* 0x30 */ void *linked;
    /* 0x34 */ s32 wrap_count;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 green_bits_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 green_bits_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ f32 unk_60[4];
} KeyedGroupVars;

typedef char KeyedGroupVarsSizeCheck[(sizeof(KeyedGroupVars) == 0x70) ? 1 : -1];

#endif /* PVARS_KEYED_GROUP_H */
