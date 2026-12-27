#ifndef STRUCTS_LEVELS_UPDATE_PATH_FOLLOWER_AI_H
#define STRUCTS_LEVELS_UPDATE_PATH_FOLLOWER_AI_H

#include "common.h"
#include "structs/vector.h"

/* Measured field-at-use prefix; no whole resident allocation size is inferred. */
typedef struct {
    int id;
    u8 gap[0xC];
    Vec4 position;
} L02_PathRef;

typedef struct {
    u8 pad0[0x20]; float f20; u16 f24; u8 pad26[0xA]; float f30;
    u8 pad34[0x1C]; float f50, f54, f58, f5c, f60;
    u8 pad64[0x1C]; float f80, f84; int f88, f8c; u8 pad90[0xC]; char *f9c;
    u8 padA0[0xD4]; float f174, f178; u8 pad17C[0x114]; L02_PathRef refs[8]; int f390, f394; u8 pad398[0x1E]; short f3b6;
} PathState;

#endif
