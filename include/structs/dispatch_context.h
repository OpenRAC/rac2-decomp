#ifndef STRUCTS_DISPATCH_CONTEXT_H
#define STRUCTS_DISPATCH_CONTEXT_H

#include "common.h"

/* What Snivelak's effects are started with. */

typedef struct {
    u8 reserved_00[0x18];
    u8 enabled, count, kind;
    u8 reserved_1b[0x65];
    u8 payload[1];
} DispatchContext;

#endif
