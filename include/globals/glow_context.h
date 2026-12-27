#ifndef GLOBALS_GLOW_CONTEXT_H
#define GLOBALS_GLOW_CONTEXT_H
#include "common.h"

/* The record of g_scene_playback_state_l09: mode/count/dest struct. */
typedef struct GlowContext {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0x18];
    /* 0x050 */ char *dest;
    /* 0x054 */ u8 pad_054[0x138];
    /* 0x18C */ s32 values[3];
    /* 0x198 */ char *object;
} GlowContext;

#endif
