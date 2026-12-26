#ifndef PVARS_PULSE_RIFLE_H
#define PVARS_PULSE_RIFLE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 1483 (MOBY_CLASS_PULSE_RIFLE).
 * Its update: UpdateScopedWeapon.
 */
typedef struct PulseRifleVars {
    /* 0x00 */ s16 zoomed;
    /* 0x02 */ s16 fire_timer;
    /* 0x04 */ f32 reload;
    /* 0x08 */ f32 zoom_max;
    /* 0x0C */ f32 zoom;
    /* 0x10 */ s32 muzzle_light;
    /* 0x14 */ s32 flash;
    /* 0x18 */ s32 handle;
    /* 0x1C */ void *record;
    /* 0x20 */ s32 sound;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 shots;
    /* 0x2C */ s16 locked;
    /* 0x2E */ s16 blink;
    /* 0x30 */ struct Moby *target;
} PulseRifleVars;

#endif /* PVARS_PULSE_RIFLE_H */
