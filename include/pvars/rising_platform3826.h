#ifndef PVARS_RISING_PLATFORM3826_H
#define PVARS_RISING_PLATFORM3826_H

#include "common.h"

/*
 * Class 3826.
 * Its update: rising_platform_update_l13.
 */
typedef struct RisingPlatform3826Vars {
    /* 0x00 */ u32 trigger_index;
    /* 0x04 */ f32 goal_z;
    /* 0x08 */ f32 base_z;
    /* 0x0C */ f32 rise_velocity;
} RisingPlatform3826Vars;

typedef char RisingPlatform3826VarsSizeCheck[(sizeof(RisingPlatform3826Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_RISING_PLATFORM3826_H */
