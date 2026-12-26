#ifndef GLOBALS_WEAPON_ENTRY_DATA_H
#define GLOBALS_WEAPON_ENTRY_DATA_H
#include "common.h"

/* One entry of g_weapon_table: per item record table (was gWeaponTable_00239BA0). */
typedef struct WeaponEntryData {
    /* 0x000 */ s32 exists;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s32 text_id;
    /* 0x00C */ u8 pad_00C[0x30];
    /* 0x03C */ u16 icon;
    /* 0x03E */ u8 pad_03E[0x8];
    /* 0x046 */ s16 text;
    /* 0x048 */ u8 pad_048[0x24];
    /* 0x06C */ s32 max_experience;
    /* 0x070 */ u8 pad_070[0x70];
} WeaponEntryData;

#endif
