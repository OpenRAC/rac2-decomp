#ifndef GLOBALS_TUTORIAL_POINTS_H
#define GLOBALS_TUTORIAL_POINTS_H
#include "common.h"

/* The record of g_tutorial_points: count and 16-byte entries. */
typedef struct TutorialPoints {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ s32 count;
    /* 0x010 */ s32 unk_010;
    /* 0x014 */ u16 *bits;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ s32 i1_c;
    /* 0x020 */ f32 pos[2][4];
    /* 0x040 */ f32 dir[2][4];
} TutorialPoints;

#endif
