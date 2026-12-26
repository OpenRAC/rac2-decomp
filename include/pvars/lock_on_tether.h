#ifndef PVARS_LOCK_ON_TETHER_H
#define PVARS_LOCK_ON_TETHER_H

#include "structs/moby.h"

/*
 * The lock-on tether: a chain of twenty points that hangs from the hero's hand to up to two locked
 * targets, with glow spots and sparks. Each level has its own copy of the update.
 */
typedef struct LockOnTetherVars {
    /* 0x00 */ f32 start[4];
    /* 0x10 */ f32 end[4];
    /* 0x20 */ Moby *first_target;
    /* 0x24 */ u8 pad_24[0x14];
    /* 0x38 */ Moby *second_target;
    /* 0x3C */ s16 pad_3C;
    /* 0x3E */ s16 point_count;
    /* 0x40 */ union {
        struct {
            u16 first_frames; /* since it holds the first target */
            u16 second_frames;
            u16 unk_44;
            u16 unk_46;
        } s;
        unsigned long q;
    } u;
} LockOnTetherVars;

typedef char LockOnTetherVarsSizeCheck[(sizeof(LockOnTetherVars) == 0x48) ? 1 : -1];

#endif /* PVARS_LOCK_ON_TETHER_H */
