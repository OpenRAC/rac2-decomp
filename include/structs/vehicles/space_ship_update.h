#ifndef STRUCTS_VEHICLES_SPACE_SHIP_UPDATE_H
#define STRUCTS_VEHICLES_SPACE_SHIP_UPDATE_H

#include "common.h"
#include "structs/vector.h"

typedef union {
    VecQuad q;
    float f[4];
    unsigned char b[16];
    unsigned short h[8];
} ScratchD708;

typedef struct {
    ScratchD708 rows[4];
} MatrixD708;

typedef struct {
    s32 count;
    s32 pad[3];
    ScratchD708 points[1];
} PathD708;

typedef struct {
    ScratchD708 direction;
    s32 owner, flags;
    u8 first, second;
    u16 objectId;
    float amount;
    s32 enabled;
    u32 opaque;
} Query;

typedef union {
    MatrixD708 matrix;
    struct { Query query; ScratchD708 direction; } query_view;
} First;

#endif
