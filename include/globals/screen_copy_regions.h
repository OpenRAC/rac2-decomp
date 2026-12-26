#ifndef GLOBALS_SCREEN_COPY_REGIONS_H
#define GLOBALS_SCREEN_COPY_REGIONS_H
#include "common.h"

/* One entry of g_screen_copy_regions: CopyRegion x y w h flags. */
typedef struct ScreenCopyRegions {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ f32 *result;
    /* 0x014 */ u32 threshold;
    /* 0x018 */ u8 pad_018[0x4];
    /* 0x01C */ s32 flags;
    /* 0x020 */ s16 unk_020;
    /* 0x022 */ s16 unk_022;
    /* 0x024 */ s16 unk_024;
    /* 0x026 */ s16 unk_026;
    /* 0x028 */ u8 pad_028[0x8];
} ScreenCopyRegions;

#endif
