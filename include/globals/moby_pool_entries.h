#ifndef GLOBALS_MOBY_POOL_ENTRIES_H
#define GLOBALS_MOBY_POOL_ENTRIES_H
#include "common.h"

/* The record of g_moby_pool_entries: count best entries. */
typedef struct MobyPoolEntries {
    /* 0x000 */ char *entry[64][4];
    /* 0x400 */ s32 count;
    /* 0x404 */ s32 best;
} MobyPoolEntries;

#endif
