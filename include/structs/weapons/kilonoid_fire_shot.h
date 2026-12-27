#ifndef STRUCTS_WEAPONS_KILONOID_FIRE_SHOT_H
#define STRUCTS_WEAPONS_KILONOID_FIRE_SHOT_H

#include "common.h"

/* The state record of the moby kilonoid_spawn spawns (its slot is at 0x38). */
typedef struct {
    char reserved[0x24];
    unsigned char alternate, shots;
    char reserved26[2];
    char *target;
    char reserved2c[0xc];
    int frame;
    float cooldown;
    int reserved40;
    short charges;
} EffectLauncherState;

#endif
