#ifndef GLOBALS_FADING_TEXT_STYLE_H
#define GLOBALS_FADING_TEXT_STYLE_H
#include "common.h"

/* The record of g_fading_text_style_l00: UIFadeState fade repeats spacing. */
typedef struct FadingTextStyle {
    /* 0x000 */ s32 buffers[7];
    /* 0x01C */ s16 buffer;
    /* 0x01E */ s16 unk_01E;
    /* 0x020 */ s16 layout;
    /* 0x022 */ s16 unk_022;
    /* 0x024 */ s16 active;
    /* 0x026 */ s16 unk_026;
    /* 0x028 */ s32 timer;
    /* 0x02C */ u8 pad_02C[0x340];
    /* 0x36C */ s32 delay;
    /* 0x370 */ s32 fade;
    /* 0x374 */ f32 slide;
    /* 0x378 */ f32 fade_378;
    /* 0x37C */ s32 repeats;
    /* 0x380 */ f32 spacing;
    /* 0x384 */ s32 style;
} FadingTextStyle;

#endif
