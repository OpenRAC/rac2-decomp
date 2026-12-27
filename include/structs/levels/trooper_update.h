#ifndef STRUCTS_LEVELS_TROOPER_UPDATE_H
#define STRUCTS_LEVELS_TROOPER_UPDATE_H

#include "common.h"

typedef struct {
    unsigned char reserved_00[0x18];
    unsigned char enabled, count, kind;
    unsigned char reserved_1b[0x65];
    unsigned char payload[1];
} DispatchContext;

#endif
