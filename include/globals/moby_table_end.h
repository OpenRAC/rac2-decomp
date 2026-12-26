#ifndef GLOBALS_MOBY_TABLE_END_H
#define GLOBALS_MOBY_TABLE_END_H
#include "common.h"

/* One entry of g_moby_l18_table_end: loop end pointer. */
typedef struct MobyTableEnd {
    /* 0x000 */ u8 pad_000[0x34];
    /* 0x034 */ u16 flags;
    /* 0x036 */ u8 pad_036[0xCA];
} MobyTableEnd;

#endif
