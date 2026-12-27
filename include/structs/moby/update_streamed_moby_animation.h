#ifndef STRUCTS_MOBY_UPDATE_STREAMED_MOBY_ANIMATION_H
#define STRUCTS_MOBY_UPDATE_STREAMED_MOBY_ANIMATION_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[0x34];
    int state, reserved;
    u8 *buffer;
    int offset;
    Moby *moby;
} AnimationStream;

#endif
