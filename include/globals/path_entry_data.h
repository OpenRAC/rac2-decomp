#ifndef GLOBALS_PATH_ENTRY_DATA_H
#define GLOBALS_PATH_ENTRY_DATA_H
#include "common.h"

/* One entry of g_paths_l11: path pointers by index. */
typedef struct PathEntryData {
    /* 0x000 */ s32 count;
    /* 0x004 */ u8 remainder[12];
} PathEntryData;

#endif
