#ifndef GLOBALS_CONVERSATION_ENTRY_LIST_H
#define GLOBALS_CONVERSATION_ENTRY_LIST_H
#include "common.h"

/* The record of g_scene_playback_state_l04: count and entries loops. */
typedef struct ConversationEntryList {
    /* 0x000 */ u8 pad_000[0x44];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ u32 *entries[16];
} ConversationEntryList;

#endif
