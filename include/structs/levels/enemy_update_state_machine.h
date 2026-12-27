#ifndef STRUCTS_LEVELS_ENEMY_UPDATE_STATE_MACHINE_H
#define STRUCTS_LEVELS_ENEMY_UPDATE_STATE_MACHINE_H

#include "common.h"

typedef struct {
    u8 reserved_00[0x18]; u8 enabled,count,kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;

#endif
