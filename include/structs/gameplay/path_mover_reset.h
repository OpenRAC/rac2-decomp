#ifndef STRUCTS_GAMEPLAY_PATH_MOVER_RESET_H
#define STRUCTS_GAMEPLAY_PATH_MOVER_RESET_H

#include "common.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathMoverVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0xF0];
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x46];
    /* 0x256 */ u16 unk_256;
    /* 0x258 */ u16 mode;
} PathMoverVars;

#endif
