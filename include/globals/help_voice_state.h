#ifndef GLOBALS_HELP_VOICE_STATE_H
#define GLOBALS_HELP_VOICE_STATE_H
#include "common.h"

/* The record of g_subtitle_state_l03: VoiceState active key. */
typedef struct HelpVoiceState {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad_004[0x20];
    /* 0x024 */ s32 key;
    /* 0x028 */ s32 type;
} HelpVoiceState;

#endif
