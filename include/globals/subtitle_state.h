#ifndef GLOBALS_SUBTITLE_STATE_H
#define GLOBALS_SUBTITLE_STATE_H
#include "common.h"

/* The record of g_subtitle_state: subtitle state machine fields (was gSubtitleState). */
typedef struct SubtitleState {
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 timer;
    /* 0x008 */ s32 half_width;
    /* 0x00C */ s32 half_height;
    /* 0x010 */ s32 unk_010;
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ s32 box_half_width;
    /* 0x01C */ s32 box_half_height;
    /* 0x020 */ s32 entry;
    /* 0x024 */ s32 pending;
    /* 0x028 */ s32 selection;
    /* 0x02C */ s32 count;
    /* 0x030 */ s32 enabled;
    /* 0x034 */ s32 wait;
    /* 0x038 */ s16 unk_038;
    /* 0x03A */ s16 flag3_a;
    /* 0x03C */ s32 countdown;
    /* 0x040 */ s32 offset;
    /* 0x044 */ s32 offset_timer;
    /* 0x048 */ s32 duration;
} SubtitleState;

#endif
