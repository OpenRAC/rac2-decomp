#ifndef GLOBALS_FADING_MOBY_ENTRY_H
#define GLOBALS_FADING_MOBY_ENTRY_H
#include "common.h"

/* One entry of g_fading_moby_list: table of fade entries (was gFadingMobyList). */
typedef struct FadingMobyEntry {
    /* 0x000 */ char *object;
    /* 0x004 */ u8 rgb[4];
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ f32 fade;
    /* 0x010 */ void *callback;
    /* 0x014 */ s32 rest[3];
} FadingMobyEntry;

#endif
