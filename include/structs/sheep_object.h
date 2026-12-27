#ifndef STRUCTS_SHEEP_OBJECT_H
#define STRUCTS_SHEEP_OBJECT_H

#include "common.h"

/* What the Sheepinator's sheep and dark sheep keep about the object that they came from. */

typedef struct {
    u8 pad00[0x54];
    s16 delay;
    s16 f56;
    u8 pad58[4];
    s32 f5C;
    s32 f60;
    u8 pad64[4];
    f32 rate;
    u8 pad6C[4];
    s32 f70;
    s32 f74;
    s32 f78;
} SheepObjectVars;

typedef struct {
    u8 pad00[0xE];
    u8 mode;
    u8 pad0F[0x17 - 0xF];
    u8 f17;
} SheepObjectLink;

#endif
