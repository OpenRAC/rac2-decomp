#ifndef STRUCTS_LEVELS_MOBY_START_PATH_MOVEMENT_H
#define STRUCTS_LEVELS_MOBY_START_PATH_MOVEMENT_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyStartVars {
    /* 0x00 */ u8 pad_00[0xA4];
    /* 0xA4 */ void *path;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
} YeedilMobyStartVars;

#endif
