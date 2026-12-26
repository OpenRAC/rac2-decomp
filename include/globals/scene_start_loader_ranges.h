#ifndef GLOBALS_SCENE_START_LOADER_RANGES_H
#define GLOBALS_SCENE_START_LOADER_RANGES_H
#include "common.h"

/* The record of g_scene_start_loader_ranges. */
typedef struct SceneStartLoaderRanges {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ s32 range_start;
    /* 0x010 */ s32 range_end;
} SceneStartLoaderRanges;

#endif
