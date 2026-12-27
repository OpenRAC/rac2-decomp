#ifndef STRUCTS_RENDER_DRAW_DOME_EFFECT_H
#define STRUCTS_RENDER_DRAW_DOME_EFFECT_H

#include "common.h"

/* The dome's state (L04_C678Vars in part_spawn_paired_sparks.c): a height per band segment, then the
   radius, the owner, the fade timer and the age the radius and heights are scaled by. */
typedef struct {
    float heights[28];
    float radius;
    void *owner;
    int timer;
    float age;
} DomeVars;

#endif
