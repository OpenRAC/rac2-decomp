#ifndef GLOBALS_LEVEL_LOAD_CONTEXT_H
#define GLOBALS_LEVEL_LOAD_CONTEXT_H
#include "common.h"

/* The record of g_level_load_context: LoadCtx data heap marks. */
typedef struct LevelLoadContext {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ char *unk_00C;
    /* 0x010 */ s32 unk_010;
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ u8 pad_01C[0x2C];
    /* 0x048 */ char *heap;
    /* 0x04C */ char *mark4_c;
    /* 0x050 */ char *mark50;
    /* 0x054 */ char *mark54;
    /* 0x058 */ char *mark58;
    /* 0x05C */ char *mark5_c;
    /* 0x060 */ char *mark60;
    /* 0x064 */ char *mark64;
} LevelLoadContext;

#endif
