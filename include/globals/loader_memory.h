#ifndef GLOBALS_LOADER_MEMORY_H
#define GLOBALS_LOADER_MEMORY_H
#include "common.h"

/* The record of g_loader_memory: LoaderMemory data. */
typedef struct LoaderMemory {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ s32 start;
    /* 0x010 */ s32 end;
    /* 0x014 */ s32 *unk_014;
    /* 0x018 */ void *archive;
    /* 0x01C */ u8 pad_01C[0x50];
    /* 0x06C */ s32 arena;
} LoaderMemory;

#endif
