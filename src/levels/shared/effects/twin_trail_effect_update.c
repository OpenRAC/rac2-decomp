#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

/* twin_trail_effect_update: scale the object with its parent and emit its two trail effects. */

#ifndef RAC2_T_QUAD_3F9368
#define RAC2_T_QUAD_3F9368
#endif


/* The bodies the retail calls reach, at 0x2D5940 and 0x33E220 in level 00. */
extern void *part_spawn_object_following_effect(void *, void *, int, float, int, int, float, int, int, int);

/* Grows the object with its parent and spawns two glowing trails each frame. */
void twin_trail_effect_update(Moby *self)
{
    Vec4 leftDir;
    Vec4 rightDir;
    MobyClass *parent;
    float scaleRatio;
    float trailFade;
    float trailLength;
    float angle;

    if (self->state == 0) {
        self->glow_color = 0x150000FF;
        moby_set_state(self, 1, -1);
    }
    if (self->state != 1) {
        return;
    }
    parent = self->pclass;
    scaleRatio = self->scale / parent->scale;
    trailLength = 243600.0f;
    trailFade = 0.1f;
    angle = FastAddRotations(self->rot[1], PER_SEC(DEG(180)));
    self->rot[1] = angle;

    leftDir.q = 0;
    leftDir.f[1] = 0.537874f;
    leftDir.f[2] = -0.378557f;
    FastVecScale(&leftDir, &leftDir, scaleRatio);
    part_spawn_object_following_effect(&leftDir, self, 0x150000FF, trailLength, -1, 1, trailFade, 2, 1, -1);

    rightDir.q = 0;
    rightDir.f[1] = 0.512307f;
    rightDir.f[2] = 0.377115f;
    FastVecScale(&rightDir, &rightDir, scaleRatio);
    part_spawn_object_following_effect(&rightDir, self, 0x150000FF, trailLength, -1, 1, trailFade, 2, 1, -1);
}
