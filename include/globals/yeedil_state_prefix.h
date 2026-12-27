#ifndef GLOBALS_YEEDIL_STATE_PREFIX_H
#define GLOBALS_YEEDIL_STATE_PREFIX_H
#include "common.h"

/* The record of g_scene_playback_state_l20: struct count mode refs. */
typedef struct YeedilStatePrefix {
    /* 0x000 */ u8 before_mode[48];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 state;
    /* 0x038 */ u8 before_count[12];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 before_objects[326];
    /* 0x18C */ char *first;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ char *second;
} YeedilStatePrefix;

#endif
