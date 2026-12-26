#ifndef GLOBALS_TUTORIAL_PROMPT_STATE_H
#define GLOBALS_TUTORIAL_PROMPT_STATE_H
#include "common.h"

/* One entry of g_tutorial_prompt_state: active id. */
typedef struct TutorialPromptState {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad_004[0x20];
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ u8 pad_028[0x4];
    /* 0x02C */ s32 count;
} TutorialPromptState;

#endif
