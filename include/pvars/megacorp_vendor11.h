#ifndef PVARS_MEGACORP_VENDOR11_H
#define PVARS_MEGACORP_VENDOR11_H

#include "common.h"

struct Moby;

/*
 * Class 11 (MOBY_CLASS_MEGACORP_VENDOR).
 * Its update: megacorp_vendor_update.
 */
typedef struct MegacorpVendor11Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ struct Moby *child;
    /* 0x10 */ u8 pad_10[0x80];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 bit;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
} MegacorpVendor11Vars;

typedef char MegacorpVendor11VarsSizeCheck[(sizeof(MegacorpVendor11Vars) == 0xA0) ? 1 : -1];

#endif /* PVARS_MEGACORP_VENDOR11_H */
