#ifndef PVARS_RISING_PLATFORM_SOUND_H
#define PVARS_RISING_PLATFORM_SOUND_H

#include "common.h"

/*
 * Class 4412.
 * Its update: rising_platform_sound_update.
 */
typedef struct RisingPlatformSoundVars {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} RisingPlatformSoundVars;

typedef char RisingPlatformSoundVarsSizeCheck[(sizeof(RisingPlatformSoundVars) == 0x10) ? 1 : -1];

#endif /* PVARS_RISING_PLATFORM_SOUND_H */
