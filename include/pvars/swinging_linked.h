#ifndef PVARS_SWINGING_LINKED_H
#define PVARS_SWINGING_LINKED_H

#include "common.h"

/*
 * Class 3196.
 * Its update: swinging_linked_moby_update.
 */
typedef struct SwingingLinkedVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ s32 velocity;
    /* 0x08 */ u8 pad_08[0x8];
} SwingingLinkedVars;

typedef char SwingingLinkedVarsSizeCheck[(sizeof(SwingingLinkedVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SWINGING_LINKED_H */
