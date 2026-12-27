#ifndef STRUCTS_SYSTEM_RUN_BOOT_TITLE_LOOP_H
#define STRUCTS_SYSTEM_RUN_BOOT_TITLE_LOOP_H

#include "common.h"

typedef struct {
    int code, count, data, size;
} LoaderBank;

typedef struct {
    int offsets[0x64 / 4];
} LoaderArchive;

typedef struct {
    int active;
    short *sequence;
} LoaderMovie;

#endif
