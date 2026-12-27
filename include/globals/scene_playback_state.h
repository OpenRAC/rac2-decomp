#ifndef GLOBALS_SCENE_PLAYBACK_STATE_H
#define GLOBALS_SCENE_PLAYBACK_STATE_H
#include "common.h"

struct Moby;

/* The record of g_scene_playback_state: scene frame/tick/objects block. */
typedef struct ScenePlaybackState {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ f32 pos[4];
    /* 0x020 */ f32 rot[4];
    /* 0x030 */ s32 selected;
    /* 0x034 */ s32 frame;
    /* 0x038 */ s32 tick;
    /* 0x03C */ s32 chunk;
    /* 0x040 */ s16 end;
    /* 0x042 */ s16 unk_042;
    /* 0x044 */ s16 count;
    /* 0x046 */ s16 restore;
    /* 0x048 */ s16 wait;
    /* 0x04A */ u8 pad_04A[0x2];
    /* 0x04C */ s32 buffer;
    /* 0x050 */ char *capture;
    /* 0x054 */ struct Moby *equipment_moby;
    /* 0x058 */ s32 done;
    /* 0x05C */ u8 pad_05C[0xC];
    /* 0x068 */ char *keys;
    /* 0x06C */ s32 start;
    /* 0x070 */ s32 destination;
    /* 0x074 */ s32 entries[70];
    /* 0x18C */ char *objects[17];
    /* 0x1D0 */ u8 pad_1D0[0x1A0];
    /* 0x370 */ s32 mode;
    /* 0x374 */ u8 pad_374[0x4];
    /* 0x378 */ s32 next_mode;
} ScenePlaybackState;

#endif
