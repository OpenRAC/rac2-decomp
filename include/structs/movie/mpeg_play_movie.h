#ifndef STRUCTS_MOVIE_MPEG_PLAY_MOVIE_H
#define STRUCTS_MOVIE_MPEG_PLAY_MOVIE_H

#include "common.h"

typedef struct {
    int frame;
    short *frames;
    char pad[0x2C];
    int field34, active, mode;
} Stream_5FB8;

#endif
