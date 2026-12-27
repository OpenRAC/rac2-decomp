#ifndef STRUCTS_EFFECTS_UPDATE_SPINNING_BLAST_PROJECTILE_H
#define STRUCTS_EFFECTS_UPDATE_SPINNING_BLAST_PROJECTILE_H

#include "common.h"

typedef struct {
    int a, b, c, d;
} __attribute__((aligned(16))) Quad16;

typedef struct {
    Quad16 next;
    HitInfo move;
    Quad16 direction;
    HitInfo area;
} ProjectileWorkspace;

#endif
