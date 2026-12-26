#ifndef GLOBALS_OBJECT_PREVIEW_STATE_H
#define GLOBALS_OBJECT_PREVIEW_STATE_H
#include "common.h"

/* The record of g_object_preview_state: preview state struct (was gObjectPreviewState). */
typedef struct ObjectPreviewState {
    /* 0x000 */ s16 state;
    /* 0x002 */ s16 frames;
    /* 0x004 */ f32 rate;
    /* 0x008 */ s16 item;
    /* 0x00A */ s16 pad1_a;
    /* 0x00C */ u8 flag1_c;
    /* 0x00D */ u8 b0_d;
    /* 0x00E */ s16 s0_e;
    /* 0x010 */ f32 from[4];
    /* 0x020 */ f32 unk_020[4];
    /* 0x030 */ char *object;
    /* 0x034 */ u8 phase;
    /* 0x035 */ u8 spin;
    /* 0x036 */ s16 alpha;
} ObjectPreviewState;

#endif
