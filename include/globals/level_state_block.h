#ifndef GLOBALS_LEVEL_STATE_BLOCK_H
#define GLOBALS_LEVEL_STATE_BLOCK_H
#include "common.h"

/* The record of g_subtitle_state_l26: struct f0 f24 check. */
typedef struct LevelStateBlock {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ u8 pad_004[0x20];
    /* 0x024 */ s32 unk_024;
} LevelStateBlock;

#endif
