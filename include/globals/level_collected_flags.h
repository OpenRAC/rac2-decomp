#ifndef GLOBALS_LEVEL_COLLECTED_FLAGS_H
#define GLOBALS_LEVEL_COLLECTED_FLAGS_H
#include "common.h"

/* The record of g_level_collected_flags: collected per id. */
typedef struct LevelCollectedFlags {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ u8 collected[1];
} LevelCollectedFlags;

#endif
