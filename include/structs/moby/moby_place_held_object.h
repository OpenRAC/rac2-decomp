#ifndef STRUCTS_MOBY_MOBY_PLACE_HELD_OBJECT_H
#define STRUCTS_MOBY_MOBY_PLACE_HELD_OBJECT_H

#include "common.h"

typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x220 - 0x118];
    u32 f220;
    u8 pad224[0x340 - 0x224];
    f32 f340[4];
    u8 pad350[0x358 - 0x350];
    u8 *f358;
} MobyPlaceHeldObjectVars;

#endif
