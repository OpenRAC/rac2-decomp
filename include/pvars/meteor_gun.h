#ifndef PVARS_METEOR_GUN_H
#define PVARS_METEOR_GUN_H

#include "common.h"

/*
 * Class 3161 (MOBY_CLASS_METEOR_GUN).
 * Its update: meteor_gun_update.
 */
typedef struct MeteorGunVars {
    /* 0x00 */ s32 charge;
    /* 0x04 */ s32 shot_slot;
    /* 0x08 */ void *buffer;
    /* 0x0C */ s32 unk_0C;
} MeteorGunVars;

#endif /* PVARS_METEOR_GUN_H */
