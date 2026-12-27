#ifndef PVARS_HINT_TRIGGER_H
#define PVARS_HINT_TRIGGER_H

#include "common.h"

/*
 * Class 3108.
 * Its update: hint_trigger_update.
 */
typedef struct HintTriggerVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 value2_c;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 value3_c;
    /* 0x40 */ u8 pad_40[0x4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ s32 value4_c;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0xC];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 value6_c;
    /* 0x70 */ u8 pad_70[0x8];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 value7_c;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x4];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 value9_c;
} HintTriggerVars;

#endif /* PVARS_HINT_TRIGGER_H */
