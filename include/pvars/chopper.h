#ifndef PVARS_CHOPPER_H
#define PVARS_CHOPPER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Classes 2169 (MOBY_CLASS_CHOPPER), 2806 (MOBY_CLASS_MULTI_STAR).
 * Its update: chopper_update.
 */
typedef struct ChopperVars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s32 first;
    /* 0x08 */ s32 second;
    /* 0x0C */ f32 cooldown;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ struct Moby *target_14;
    /* 0x18 */ struct Moby *target_18;
    /* 0x1C */ s16 acquire;
    /* 0x1E */ s16 release;
} ChopperVars;

#endif /* PVARS_CHOPPER_H */
