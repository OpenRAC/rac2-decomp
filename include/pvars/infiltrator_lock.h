#ifndef PVARS_INFILTRATOR_LOCK_H
#define PVARS_INFILTRATOR_LOCK_H

#include "common.h"

struct Moby;

/*
 * Class 2857 (MOBY_CLASS_INFILTRATOR_LOCK).
 * Its update: infiltrator_lock_update.
 */
typedef struct InfiltratorLockVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ struct Moby *child;
    /* 0x5C */ u8 pad_5C[0x8];
    /* 0x64 */ s32 active_gadget_item;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x10];
} InfiltratorLockVars;

typedef char InfiltratorLockVarsSizeCheck[(sizeof(InfiltratorLockVars) == 0x80) ? 1 : -1];

#endif /* PVARS_INFILTRATOR_LOCK_H */
