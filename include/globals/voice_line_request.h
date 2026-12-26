#ifndef GLOBALS_VOICE_LINE_REQUEST_H
#define GLOBALS_VOICE_LINE_REQUEST_H
#include "common.h"

/* The record of g_voice_line_request. */
typedef struct VoiceLineRequest {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad_004[0x20];
    /* 0x024 */ s32 key;
    /* 0x028 */ s32 selection;
    /* 0x02C */ u8 pad_02C[0x14];
    /* 0x040 */ s32 unk_040;
    /* 0x044 */ s32 unk_044;
} VoiceLineRequest;

#endif
