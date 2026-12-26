#ifndef GLOBALS_DIALOGUE_TALK_STATE_H
#define GLOBALS_DIALOGUE_TALK_STATE_H
#include "common.h"

/* The record of g_dialogue_talk_state: DialogTalk struct in dialogue node. */
typedef struct DialogueTalkState {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ struct Moby *moby;
    /* 0x008 */ void *dialog;
    /* 0x00C */ s32 unk_0_C;
    /* 0x010 */ s32 text;
} DialogueTalkState;

#endif
