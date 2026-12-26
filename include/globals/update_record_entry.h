#ifndef GLOBALS_UPDATE_RECORD_ENTRY_H
#define GLOBALS_UPDATE_RECORD_ENTRY_H
#include "common.h"

/* One entry of g_update_record_table: key busy fields. */
typedef struct UpdateRecordEntry {
    /* 0x000 */ u32 fields[25];
    /* 0x064 */ s32 key;
    /* 0x068 */ u32 busy;
    /* 0x06C */ u32 tail[9];
} UpdateRecordEntry;

#endif
