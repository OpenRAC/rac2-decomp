#ifndef GLOBALS_FADING_TEXT_LAYOUTS_H
#define GLOBALS_FADING_TEXT_LAYOUTS_H
#include "common.h"

/* One entry of g_fading_text_layouts_l00: UIFadeEntry layouts. */
typedef struct FadingTextLayouts {
    /* 0x000 */ s32 key;
    /* 0x004 */ s32 base;
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ s32 unk_00C;
    /* 0x010 */ s32 width;
    /* 0x014 */ s32 top;
    /* 0x018 */ s32 mode;
    /* 0x01C */ s32 count;
    /* 0x020 */ s32 step;
    /* 0x024 */ s32 duration;
} FadingTextLayouts;

#endif
