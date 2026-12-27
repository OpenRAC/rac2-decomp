#ifndef STRUCTS_ENEMIES_RECEIVER_BOT_UPDATE_TARGETING_H
#define STRUCTS_ENEMIES_RECEIVER_BOT_UPDATE_TARGETING_H

#include "common.h"

/* Typed views cover the fields this update reads; unknown fields retain their offsets. */
typedef union {
    u16 uh[0x150];
    u32 ui[0xA8];
} HistoryView;

typedef union {
    u8 b[0x20];
    float f[8];
} PositionView;

#endif
