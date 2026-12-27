#ifndef GLOBALS_SCENE_OBJECTS_H
#define GLOBALS_SCENE_OBJECTS_H
#include "common.h"

/* The record of g_scene_playback_state_l05: Scene05 count objects. */
typedef struct SceneObjects {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ char *objects[3];
} SceneObjects;

#endif
