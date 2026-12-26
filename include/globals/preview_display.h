#ifndef GLOBALS_PREVIEW_DISPLAY_H
#define GLOBALS_PREVIEW_DISPLAY_H
#include "common.h"

/* The record of g_preview_display: timer and choice fields. */
typedef struct PreviewDisplay {
    /* 0x000 */ u8 pad_000[0x34];
    /* 0x034 */ s32 choice;
    /* 0x038 */ u8 pad_038[0x4];
    /* 0x03C */ s32 timer;
} PreviewDisplay;

#endif
