#ifndef PVARS_EMITTER_ALT_H
#define PVARS_EMITTER_ALT_H

#include "common.h"

/*
 * Class 4778.
 * Its update: emitter_alt_update.
 */
typedef struct EmitterAltVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 child_index;
    /* 0x08 */ s32 timer;
    /* 0x0C */ u8 pad_0C[0x4];
} EmitterAltVars;

typedef char EmitterAltVarsSizeCheck[(sizeof(EmitterAltVars) == 0x10) ? 1 : -1];

#endif /* PVARS_EMITTER_ALT_H */
