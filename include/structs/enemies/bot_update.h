#ifndef STRUCTS_ENEMIES_BOT_UPDATE_H
#define STRUCTS_ENEMIES_BOT_UPDATE_H

#include "common.h"

typedef struct {
    u8 reserved00[0x18]; u8 enabled, count, kind; u8 reserved1B[0x65]; u8 payload[1];
} DispatchContext;

#endif
