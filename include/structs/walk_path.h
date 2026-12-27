#ifndef STRUCTS_WALK_PATH_H
#define STRUCTS_WALK_PATH_H

#include "common.h"

/* Where a creature is on its path. */

typedef struct {
    char pad0[0xC4];
    char *path;
    short cur;
    short goal;
} WalkPath;

#endif
