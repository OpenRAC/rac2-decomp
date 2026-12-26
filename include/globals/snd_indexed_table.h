#ifndef GLOBALS_SND_INDEXED_TABLE_H
#define GLOBALS_SND_INDEXED_TABLE_H
#include "common.h"

/* The record of g_snd_indexed_table: table in snd_play_indexed. */
typedef struct SndIndexedTable {
    /* 0x000 */ s32 items[21];
} SndIndexedTable;

#endif
