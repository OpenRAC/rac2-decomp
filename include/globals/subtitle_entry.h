#ifndef GLOBALS_SUBTITLE_ENTRY_H
#define GLOBALS_SUBTITLE_ENTRY_H
#include "common.h"

/* One entry of g_subtitle_entries: subtitle entry table. */
typedef struct SubtitleEntry {
    /* 0x000 */ u8 *text;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s32 voice_id;
    /* 0x00C */ s32 unk0_C;
} SubtitleEntry;

#endif
