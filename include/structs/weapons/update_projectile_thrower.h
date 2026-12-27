#ifndef STRUCTS_WEAPONS_UPDATE_PROJECTILE_THROWER_H
#define STRUCTS_WEAPONS_UPDATE_PROJECTILE_THROWER_H

#include "common.h"

typedef struct {
    char pad0[0x80]; float launchOrigin[4];
    char pad90[0x148]; int action; char pad1DC[0x554]; char aimMatrix[48];
    float aimX, aimY;
    char pad768[0xAC8]; int fireMask;
    char pad1234[0x105C]; unsigned char *moby; int mode;
    char pad2298[0x20]; unsigned char active; char pad22B9[3]; unsigned char locked;
} ThrowHero;

typedef struct {
    char pad[0x54];
    float speed;
    char tail[0x88];
} ThrowClass;

#endif
