#ifndef PVARS_MEGACORP_VENDOR11_H
#define PVARS_MEGACORP_VENDOR11_H

#include "structs/moby_blocks.h"

#include "common.h"

struct Moby;

/* Moby.state */
enum MegacorpVendor11State {
    VENDOR_IS_FAR = 1,
    VENDOR_IS_NEAR = 2,
    VENDOR_IS_OPEN = 3,
    VENDOR_OPENS = 4
};

/*
 * Class 11 (MOBY_CLASS_MEGACORP_VENDOR).
 * Its update: megacorp_vendor_update.
 */
typedef struct MegacorpVendor11Vars {
    /* 0x00 */ s32 is_talking;
    /* 0x04 */ s32 has_greeted;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ struct Moby *child;
    /* 0x10 */ Manipulator parts[2];
    /* 0x90 */ f32 glow;
    /* 0x94 */ s32 bit;
    /* 0x98 */ s32 hide_when_done;
    /* 0x9C */ u8 pad_9C[0x4];
} MegacorpVendor11Vars;

typedef char MegacorpVendor11VarsSizeCheck[(sizeof(MegacorpVendor11Vars) == 0xA0) ? 1 : -1];

#endif /* PVARS_MEGACORP_VENDOR11_H */
