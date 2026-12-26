#ifndef GLOBALS_CONTACT_PUSH_ENTRY_DATA_H
#define GLOBALS_CONTACT_PUSH_ENTRY_DATA_H
#include "common.h"

/* One entry of g_contact_l03_push_table: Entry table indexed by moby. */
typedef struct ContactPushEntryData {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ f32 f1_c;
    /* 0x020 */ u8 *unk_020;
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ u8 unk_028;
    /* 0x029 */ u8 pad_029[0x3];
    /* 0x02C */ f32 f2_c;
    /* 0x030 */ s32 unk_030;
    /* 0x034 */ u8 pad_034[0x4];
    /* 0x038 */ u8 *unk_038;
    /* 0x03C */ u8 pad_03C[0x4];
} ContactPushEntryData;

#endif
