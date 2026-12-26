#ifndef PVARS_HELP_VOICE_H
#define PVARS_HELP_VOICE_H

#include "common.h"

/*
 * Class 3109.
 * Its update: endako_help_voice_update.
 */
typedef struct HelpVoiceVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ s32 cuboid_index_10;
    /* 0x14 */ s32 cuboid_index_14;
    /* 0x18 */ s32 cuboid_index_18;
    /* 0x1C */ s32 cuboid_index_1C;
    /* 0x20 */ s32 area_20;
    /* 0x24 */ s32 cuboid_index_24;
    /* 0x28 */ s32 area_28;
    /* 0x2C */ s32 exclude;
    /* 0x30 */ s32 grapple_count;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ s32 area_40;
    /* 0x44 */ u8 pad_44[0x8];
    /* 0x4C */ s32 cuboid_index_4C;
    /* 0x50 */ u8 pad_50[0x4];
    /* 0x54 */ s32 area_54;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ s32 timer;
    /* 0x64 */ s32 cuboid_index_64;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 cuboid_index_6C;
    /* 0x70 */ s32 reset_cuboid;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 cuboid_index_78;
    /* 0x7C */ s32 cuboid_index_7C;
    /* 0x80 */ s32 condition_list;
    /* 0x84 */ u8 pad_84[0xC];
} HelpVoiceVars;

typedef char HelpVoiceVarsSizeCheck[(sizeof(HelpVoiceVars) == 0x90) ? 1 : -1];

#endif /* PVARS_HELP_VOICE_H */
