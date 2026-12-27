#ifndef STRUCTS_MOVIE_UPDATE_PLAYBACK_SCENE_H
#define STRUCTS_MOVIE_UPDATE_PLAYBACK_SCENE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    char pad00[0x24];
    int requestedFrame, requestFlags;
    char pad2C[0x40];
    short streamPosition;
    char pad6E[4];
    short mode;
} PlaybackStream;

typedef struct {
    int count;
    char pad04[0xC];
    Vec4f points[1];
} PlaybackCurve;

typedef struct {
    char pad00[0x10];
    unsigned char n10;
    char pad11[2];
    unsigned char n13;
    char pad14[8];
    int a1C[1];
} PlaybackBones;

#endif
