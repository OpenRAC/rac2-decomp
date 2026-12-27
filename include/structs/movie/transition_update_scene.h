#ifndef STRUCTS_MOVIE_TRANSITION_UPDATE_SCENE_H
#define STRUCTS_MOVIE_TRANSITION_UPDATE_SCENE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    int pad, data_offset;
    char gap[0x48];
    int scenes[5];
} TransitionHeader;

typedef struct {
    int offset, size;
} TransitionChunk;

typedef struct {
    char pad[0xc0];
    Vec4f basis[3];
} MatrixEntity;

#endif
