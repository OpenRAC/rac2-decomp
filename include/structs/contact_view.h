#ifndef STRUCTS_CONTACT_VIEW_H
#define STRUCTS_CONTACT_VIEW_H

#include "common.h"
#include "structs/vector.h"

/* What the hero's collision reports: the hit and the direction of the surface. */

typedef struct {
    unsigned char pad0[0x18]; int contact; int count;
    unsigned char pad20[0x20]; Vec4f normal;
} HeroContactView;

#endif
