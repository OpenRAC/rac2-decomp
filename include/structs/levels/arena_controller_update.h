#ifndef STRUCTS_LEVELS_ARENA_CONTROLLER_UPDATE_H
#define STRUCTS_LEVELS_ARENA_CONTROLLER_UPDATE_H

#include "common.h"

/* One 26-byte class record: the six target counts, then the flag bytes. */
typedef struct {
    s16 h[10];
    u8 b[6];
} JobaRecord;

typedef struct {
    s16 count;
    JobaRecord *records;
    s32 id;
} JobaClass;

#endif
