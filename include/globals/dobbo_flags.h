#ifndef GLOBALS_DOBBO_FLAGS_H
#define GLOBALS_DOBBO_FLAGS_H
#include "common.h"

/* The record of g_dobbo_flags: from uses. */
typedef struct DobboFlags {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ u8 spent[1];
} DobboFlags;

#endif
