#ifndef PVARS_HANGING_OBJECT_H
#define PVARS_HANGING_OBJECT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3974.
 * Its update: hanging_object_update.
 */
typedef struct HangingObjectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *parent;
    /* 0x14 */ s32 mode;
    /* 0x18 */ void *follower;
} HangingObjectVars;

#endif /* PVARS_HANGING_OBJECT_H */
