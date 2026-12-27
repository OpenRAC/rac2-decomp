#ifndef PVARS_KEYED_OBJECT_H
#define PVARS_KEYED_OBJECT_H

#include "common.h"

struct Moby;

/*
 * An object that is put at the place of its key.
 * Its function: keyed_object_place.
 */
typedef struct KeyedObjectVars {
    /* 0x00 */ u8 pad_00[0x2E];
    /* 0x2E */ s16 placed;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s16 is_alternate;
    /* 0x42 */ s16 active;
    /* 0x44 */ u8 *target;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 direction[4];
} KeyedObjectVars;

#endif /* PVARS_KEYED_OBJECT_H */
