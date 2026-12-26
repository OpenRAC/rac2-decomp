#ifndef GLOBALS_REGION_GROUP_ENTRY_H
#define GLOBALS_REGION_GROUP_ENTRY_H
#include "common.h"

/* One entry of g_region_group_table: region groups data. */
typedef struct RegionGroupEntry {
    /* 0x000 */ s32 count;
    /* 0x004 */ char *unk_004;
    /* 0x008 */ char *unk_008;
    /* 0x00C */ char *p_c;
    /* 0x010 */ char *unk_010;
    /* 0x014 */ char *unk_014;
    /* 0x018 */ u8 pad_018[0x18];
} RegionGroupEntry;

#endif
