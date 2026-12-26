#ifndef PVARS_RISING_PLATFORM3826_H
#define PVARS_RISING_PLATFORM3826_H

#include "common.h"

/*
 * Class 3826.
 * Its update: rising_l13_platform_update.
 */
typedef struct RisingPlatform3826Vars {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} RisingPlatform3826Vars;

typedef char RisingPlatform3826VarsSizeCheck[(sizeof(RisingPlatform3826Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_RISING_PLATFORM3826_H */
