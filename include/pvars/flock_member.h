#ifndef PVARS_FLOCK_MEMBER_H
#define PVARS_FLOCK_MEMBER_H

#include "common.h"

struct Moby;

/*
 * Class 1886.
 * Its update: flock_member_update.
 */
typedef struct FlockMemberVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u8 kind_byte;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 slot_byte;
} FlockMemberVars;

#endif /* PVARS_FLOCK_MEMBER_H */
