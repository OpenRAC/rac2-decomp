#ifndef PVARS_FLOCK_MEMBER_H
#define PVARS_FLOCK_MEMBER_H

#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 1886.
 * Its update: flock_member_update.
 */
typedef struct FlockMemberVars {
    /* 0x00 */ Vec4 velocity;
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ struct Moby *successor;      /* the new member that takes its place */
    /* 0x18 */ s16 timeout;
    /* 0x1A */ u8 handoff;                  /* 1: the successor grows while this one shrinks */
    /* 0x1B */ u8 cooldown;
    /* 0x1C */ u8 slot;
    /* 0x1D */ u8 pad_1D[0x3];
} FlockMemberVars;

#endif /* PVARS_FLOCK_MEMBER_H */
