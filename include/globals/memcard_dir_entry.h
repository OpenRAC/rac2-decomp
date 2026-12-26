#ifndef GLOBALS_MEMCARD_DIR_ENTRY_H
#define GLOBALS_MEMCARD_DIR_ENTRY_H
#include "common.h"

/* One entry of g_memcard_dir_entries: McDirEntry array. */
typedef struct MemcardDirEntry {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ u32 size;
    /* 0x014 */ u8 pad_014[0xC];
    /* 0x020 */ s8 name[32];
} MemcardDirEntry;

#endif
