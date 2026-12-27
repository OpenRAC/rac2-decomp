#ifndef GLOBALS_TUTORIAL_PROBE_CONTEXT_H
#define GLOBALS_TUTORIAL_PROBE_CONTEXT_H
#include "common.h"

/* The record of g_scene_playback_state_l00: Context state timer objects. */
typedef struct TutorialProbeContext {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 state;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0xA];
    /* 0x050 */ char *out;
    /* 0x054 */ u8 pad_054[0x138];
    /* 0x18C */ void *objects[1];
    /* 0x190 */ u8 pad_190[0x4];
    /* 0x194 */ s32 first;
    /* 0x198 */ s32 second;
} TutorialProbeContext;

#endif
