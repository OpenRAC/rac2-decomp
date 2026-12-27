#ifndef STRUCTS_HERO_INITIALIZE_HERO_H
#define STRUCTS_HERO_INITIALIZE_HERO_H

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef union {
    unsigned char b[0x2540];
    unsigned short h[0x12A0];
    int i[0x950];
    float f[0x950];
    Moby *m[0x950];
    VecQuad q[0x254];
} HeroStateView;

typedef struct {
    Vec4 pos, rot;
} Placement;

#endif
