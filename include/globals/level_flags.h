#ifndef GLOBALS_LEVEL_FLAGS_H
#define GLOBALS_LEVEL_FLAGS_H
#include "common.h"

/* The record of g_level_flags: LevelFlags. */
typedef struct LevelFlags {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ u8 flags[1];
} LevelFlags;

#endif
