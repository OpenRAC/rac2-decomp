#ifndef PVARS_VAPORIZER_H
#define PVARS_VAPORIZER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3076 (MOBY_CLASS_VAPORIZER).
 * Its update: vaporizer_update.
 */
typedef struct VaporizerVars {
    /* 0x00 */ s16 scoped;
    /* 0x02 */ s16 firing_delay;
    /* 0x04 */ f32 cooldown;
    /* 0x08 */ f32 initial_fov;
    /* 0x0C */ f32 zoom_fov;
    /* 0x10 */ s32 muzzle_light;
    /* 0x14 */ s32 flash_timer;
    /* 0x18 */ s32 weapon_slot;
    /* 0x1C */ s32 sound;
    /* 0x20 */ void *resource_base;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s16 targeting;
    /* 0x2A */ s16 target_frames;
    /* 0x2C */ struct Moby *target;
} VaporizerVars;

#endif /* PVARS_VAPORIZER_H */
