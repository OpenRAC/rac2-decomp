#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vec;
extern void moby_set_state(void *, int, int);
extern float FastAddRotations(float, float);
extern void FastVecScale(void *, void *, float);
extern void *part_spawn_object_following_effect(void *, void *, int, int, int, float, float, int, int, int);

/* Per frame for the twin trail effect: starts it, then spawns two following particle trails at fixed offsets on the object, scaled by its progress (PAL: same as v1.01). */
void twin_trail_effect_update_pal(Moby *self)
{
    Vec offset_a;
    Vec offset_b;
    char *vars;
    float scale;
    float fade_step;
    float lifetime_scale;
    float angle;

    if (self->state == 0) {
        self->glow_color = 0x150000FF;
        moby_set_state(self, 1, -1);
    }
    if (self->state != 1) {
        return;
    }
    vars = self->pclass;
    scale = self->scale / *(float *)(vars + 0x24);
    lifetime_scale = 243600.0f;
    fade_step = 0.1f;
    angle = FastAddRotations(self->rot[1], 0.062831864f);
    self->rot[1] = angle;

    offset_a.q = 0;
    offset_a.f[1] = 0.5378739833831787f;
    offset_a.f[2] = -0.3785569965839386f;
    FastVecScale(&offset_a, &offset_a, scale);
    part_spawn_object_following_effect(&offset_a, self, 0x150000FF, -1, 1, lifetime_scale, fade_step, 2, 1, -1);

    offset_b.q = 0;
    offset_b.f[1] = 0.5123069882392883f;
    offset_b.f[2] = 0.37711501121520996f;
    FastVecScale(&offset_b, &offset_b, scale);
    part_spawn_object_following_effect(&offset_b, self, 0x150000FF, -1, 1, lifetime_scale, fade_step, 2, 1, -1);
}
