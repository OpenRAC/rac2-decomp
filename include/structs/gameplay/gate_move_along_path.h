#ifndef STRUCTS_GAMEPLAY_GATE_MOVE_ALONG_PATH_H
#define STRUCTS_GAMEPLAY_GATE_MOVE_ALONG_PATH_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Gate2Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *controller;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 path_node;
    /* 0x18 */ void *path;
} Gate2Vars;

#endif
