#ifndef PVARS_ARANOS_LINKED_PAIR_H
#define PVARS_ARANOS_LINKED_PAIR_H

#include "common.h"

/*
 * Class 4857.
 * Its update: linked_pair_watcher_update.
 */
typedef struct AranosLinkedPairVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 first_moby;
    /* 0x08 */ s32 second_moby;
    /* 0x0C */ u8 pad_0C[0x4];
} AranosLinkedPairVars;

typedef char AranosLinkedPairVarsSizeCheck[(sizeof(AranosLinkedPairVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ARANOS_LINKED_PAIR_H */
