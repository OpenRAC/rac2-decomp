#ifndef GLOBALS_SCENE_START_PLAYBACK_RECORD_H
#define GLOBALS_SCENE_START_PLAYBACK_RECORD_H
#include "common.h"

/* The record of g_scene_start_playback_record. */
typedef struct SceneStartPlaybackRecord {
    /* 0x000 */ u8 pad_000[0x34];
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0x34];
    /* 0x06C */ s32 start_window;
    /* 0x070 */ s32 destination_window;
} SceneStartPlaybackRecord;

#endif
