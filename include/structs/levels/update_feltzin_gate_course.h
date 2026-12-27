#ifndef STRUCTS_LEVELS_UPDATE_FELTZIN_GATE_COURSE_H
#define STRUCTS_LEVELS_UPDATE_FELTZIN_GATE_COURSE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    u8 pad00[0x10];
    Vec4 position;
    u8 pad20[0x10];
    u8 opacity;
    u8 pad31;
    s16 mode;
    u16 flags;
    u8 pad36[0x8A];
    Vec4 forward;
    Vec4 right;
    Vec4 up;
} GateMoby;

typedef struct {
    s32 count;
    s32 pad04[3];
    Vec4 points[1];
} GatePath;

#endif
