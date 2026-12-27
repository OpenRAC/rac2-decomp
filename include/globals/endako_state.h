#ifndef GLOBALS_ENDAKO_STATE_H
#define GLOBALS_ENDAKO_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l03: EndakoState count objects. */
typedef struct EndakoState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x14A];
    /* 0x190 */ u8 *light_moby;
    /* 0x194 */ u8 *unk_194;
} EndakoState;

#endif
