#ifndef PVARS_VISIBOMB_GUN_H
#define PVARS_VISIBOMB_GUN_H

#include "common.h"

/*
 * Class 163 (MOBY_CLASS_VISIBOMB_GUN).
 * Its update: visibomb_gun_update.
 */
typedef struct VisibombGunVars {
    /* 0x00 */ s32 fire_delay;
    /* 0x04 */ s32 missile;
} VisibombGunVars;

#endif /* PVARS_VISIBOMB_GUN_H */
