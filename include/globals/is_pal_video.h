#ifndef GLOBALS_IS_PAL_VIDEO_H
#define GLOBALS_IS_PAL_VIDEO_H
#include "common.h"

/* The record of g_is_pal_video: selects 0.14 vs 0.1167 fade step (7/50 vs 7/60) (was gIsPalVideo). */
typedef struct IsPalVideo {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ u8 pad_004[0x4];
    /* 0x008 */ s32 mode;
    /* 0x00C */ s32 slider1;
    /* 0x010 */ s32 slider0;
    /* 0x014 */ u8 pad_014[0x10];
    /* 0x024 */ u8 language;
} IsPalVideo;

#endif
