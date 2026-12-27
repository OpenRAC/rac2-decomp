#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

extern void *part_spawn_object_following_effect(void *, void *, int, int, int, float, float, int, int, int);

/* Per frame for the twin trail effect: starts it, then spawns two following particle trails at fixed offsets on the object, scaled by its progress (PAL: same as v1.01). */
void twin_trail_effect_update_pal(Moby *self)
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
    angle = FastAddRotations(self->rot[1], PAL_SPEED(PER_SEC(DEG(180))));
    self->rot[1] = angle;

    leftDir.q = 0;
    leftDir.f[1] = 0.537874f;
    leftDir.f[2] = -0.378557f;
    FastVecScale(&leftDir, &leftDir, scaleRatio);
    part_spawn_object_following_effect(&leftDir, self, 0x150000FF, -1, 1, trailLength, trailFade, 2, 1, -1);

    rightDir.q = 0;
    rightDir.f[1] = 0.512307f;
    rightDir.f[2] = 0.377115f;
    FastVecScale(&rightDir, &rightDir, scaleRatio);
    part_spawn_object_following_effect(&rightDir, self, 0x150000FF, -1, 1, trailLength, trailFade, 2, 1, -1);
}
