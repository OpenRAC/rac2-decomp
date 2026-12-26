#ifndef PVARS_EMITTER_H
#define PVARS_EMITTER_H

#include "common.h"

/*
 * Class 4764.
 * Its update: emitter_update.
 */
typedef struct EmitterVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 child_index;
    /* 0x08 */ s32 timer;
    /* 0x0C */ u8 pad_0C[0x4];
} EmitterVars;

typedef char EmitterVarsSizeCheck[(sizeof(EmitterVars) == 0x10) ? 1 : -1];

#endif /* PVARS_EMITTER_H */
