#ifndef PVARS_FLOCK_MEMBER_H
#define PVARS_FLOCK_MEMBER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 1886.
 * Its update: flock_member_update.
 */
typedef struct FlockMemberVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ void *successor;
    /* 0x18 */ s16 timeout;
    /* 0x1A */ u8 kind_byte;
    /* 0x1B */ u8 cooldown;
    /* 0x1C */ u8 slot_byte;
    /* 0x1D */ u8 pad_1D[0x3];
} FlockMemberVars;

#endif /* PVARS_FLOCK_MEMBER_H */
