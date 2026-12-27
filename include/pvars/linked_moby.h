#ifndef PVARS_LINKED_MOBY_H
#define PVARS_LINKED_MOBY_H

#include "common.h"

struct Moby;

/*
 * An object that is tied to another one.
 * Its function: UpdateMobyLinks.
 */
typedef struct LinkedMobyVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 progress;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ s16 count;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 pad_4C[0x6];
    /* 0x52 */ s16 is_linked;
    /* 0x54 */ u8 *linked;
    /* 0x58 */ s32 frames;
} LinkedMobyVars;

#endif /* PVARS_LINKED_MOBY_H */
