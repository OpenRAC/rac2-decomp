#ifndef STRUCTS_SYSTEM_LOAD_DISC_TABLE_ENTRY_FOR_DRAW_H
#define STRUCTS_SYSTEM_LOAD_DISC_TABLE_ENTRY_FOR_DRAW_H

#include "common.h"

typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1c[0x1C];
    unsigned long f38;
} SelectState;

#endif
