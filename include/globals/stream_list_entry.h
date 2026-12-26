#ifndef GLOBALS_STREAM_LIST_ENTRY_H
#define GLOBALS_STREAM_LIST_ENTRY_H
#include "common.h"

/* One entry of g_stream_list_entries, g_stream_list_entries_2: compared to entries. */
typedef struct StreamListEntry {
    /* 0x000 */ s16 text;
    /* 0x002 */ s16 action;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s16 text2;
    /* 0x00A */ u16 fade_timer;
} StreamListEntry;

#endif
