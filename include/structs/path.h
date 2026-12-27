#ifndef STRUCTS_PATH_H
#define STRUCTS_PATH_H

#include "common.h"
#include "structs/vector.h"

/* A path of the level: points joined by straight pieces. */
typedef struct LevelPath {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 pad_04[3];
    /* 0x10 */ Vec4A points[1]; /* count of them. w is the length of the piece that starts here, or a mark of the moby that uses the path */
} LevelPath;

#endif
