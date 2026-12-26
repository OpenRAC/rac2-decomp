#ifndef PVARS_RISING_PLATFORM_SOUND_H
#define PVARS_RISING_PLATFORM_SOUND_H

#include "common.h"

/*
 * Class 4412.
 * Its update: rising_platform_sound_update.
 */
typedef struct RisingPlatformSoundVars {
    /* 0x00 */ u32 trigger_index;
    /* 0x04 */ f32 goal_z;
    /* 0x08 */ f32 base_z;
    /* 0x0C */ f32 rise_velocity;
} RisingPlatformSoundVars;

typedef char RisingPlatformSoundVarsSizeCheck[(sizeof(RisingPlatformSoundVars) == 0x10) ? 1 : -1];

#endif /* PVARS_RISING_PLATFORM_SOUND_H */
