#ifndef PVARS_GROUP_SWITCH_H
#define PVARS_GROUP_SWITCH_H

#include "common.h"

/*
 * Classes 2155, 2157.
 * Its update: group_switch_update.
 */
typedef struct GroupSwitchVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 deceleration;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ void *path;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ f32 next_speed;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 loop;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ f32 phase;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 sound;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x8];
} GroupSwitchVars;

typedef char GroupSwitchVarsSizeCheck[(sizeof(GroupSwitchVars) == 0x70) ? 1 : -1];

#endif /* PVARS_GROUP_SWITCH_H */
