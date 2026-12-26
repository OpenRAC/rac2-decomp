#ifndef PVARS_HERO_PULL_AND_HURT_ON_CONTACT_H
#define PVARS_HERO_PULL_AND_HURT_ON_CONTACT_H

#include "common.h"

/*
 * Class 3122.
 * Its update: hero_pull_and_hurt_on_contact.
 */
typedef struct HeroPullAndHurtOnContactVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ u8 pad_04[0xC];
} HeroPullAndHurtOnContactVars;

typedef char HeroPullAndHurtOnContactVarsSizeCheck[(sizeof(HeroPullAndHurtOnContactVars) == 0x10) ? 1 : -1];

#endif /* PVARS_HERO_PULL_AND_HURT_ON_CONTACT_H */
