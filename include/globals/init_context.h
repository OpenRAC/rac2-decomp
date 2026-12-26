#ifndef GLOBALS_INIT_CONTEXT_H
#define GLOBALS_INIT_CONTEXT_H
#include "common.h"

/* The record of g_init_context: InitContext. */
typedef struct InitContext {
    /* 0x000 */ s32 state;
    /* 0x004 */ u8 pad_004[0x8];
    /* 0x00C */ s32 mode;
    /* 0x010 */ u8 pad_010[0x18];
    /* 0x028 */ f32 height;
    /* 0x02C */ u8 pad_02C[0xC];
    /* 0x038 */ f32 second_height;
} InitContext;

#endif
