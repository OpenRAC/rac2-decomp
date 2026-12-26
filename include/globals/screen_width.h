#ifndef GLOBALS_SCREEN_WIDTH_H
#define GLOBALS_SCREEN_WIDTH_H
#include "common.h"

/* The record of g_screen_width: clamp bound x (was gScreenWidth). */
typedef struct ScreenWidth {
    /* 0x000 */ s32 width;
    /* 0x004 */ s32 height;
    /* 0x008 */ s32 half_width;
    /* 0x00C */ s32 half_height;
    /* 0x010 */ s32 left;
    /* 0x014 */ s32 top;
    /* 0x018 */ s32 right;
    /* 0x01C */ s32 bottom;
} ScreenWidth;

#endif
