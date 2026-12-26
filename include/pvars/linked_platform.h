#ifndef PVARS_LINKED_PLATFORM_H
#define PVARS_LINKED_PLATFORM_H

#include "common.h"

/*
 * Class 3126.
 * Its update: UpdateLinkedPlatformController.
 */
typedef struct LinkedPlatformVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 duration_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 cuboid_index_28;
    /* 0x2C */ s32 cuboid_index_2C;
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad_40[0x8];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 group_50;
    /* 0x54 */ s32 group_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 cuboid_index_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 duration_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 request_key;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ s32 unk_8C;
} LinkedPlatformVars;

typedef char LinkedPlatformVarsSizeCheck[(sizeof(LinkedPlatformVars) == 0x90) ? 1 : -1];

#endif /* PVARS_LINKED_PLATFORM_H */
