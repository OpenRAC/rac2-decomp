#ifndef PVARS_ARENA_CROWD_H
#define PVARS_ARENA_CROWD_H

#include "common.h"

/*
 * Class 4718 (MOBY_CLASS_ARENA_CROWD).
 * Its update: arena_crowd_update.
 */
typedef struct ArenaCrowdVars {
    /* 0x00 */ s32 watched_moby;
    /* 0x04 */ u8 pad_04[0xC];
} ArenaCrowdVars;

typedef char ArenaCrowdVarsSizeCheck[(sizeof(ArenaCrowdVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ARENA_CROWD_H */
