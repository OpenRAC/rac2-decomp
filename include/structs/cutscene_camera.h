#ifndef STRUCTS_CUTSCENE_CAMERA_H
#define STRUCTS_CUTSCENE_CAMERA_H

#include "common.h"

/* The camera keys of a cutscene. */

typedef struct {
    u8 pad00[0xC];
    u8 kind;
    u8 pad0D[3];
    f32 w0[4];
} CamRec;

typedef struct {
    u8 pad00[0x38];
    s32 index;
    u8 pad3C[0x68 - 0x3C];
    CamRec *recs;
} CamList;

#endif
