#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));
extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void euler_to_matrix(void *, void *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Updates the hero model for one special state. It tilts the model and copies a height value onto it, then moves the model by a small offset (PAL). */
void hero_update_model_tilt_pal(void)
{
    Hero *o = &g_hero;
    float v[4];
    float m[16];

    if (o->state.current == HERO_STATE_FREEZE_IN_WATER)
        math_update_wrapped_angle_offset(o->moby, &o->bob_phase, &o->bob_offset, 0.3f, 0.13962635f, -1.0f);
    if (*(short *)((char *)(u8 *)o + 0x6BC) == 0)
        return;
    if (o->rail_switching != 0)
        return;
    o->moby->rot[1] = o->unk_6B0;
    *(TI128 *)v = 0;
    v[2] = 2.0f;
    euler_to_matrix(m, o->moby->rot);
    transform_vector(v, v, m);
    FastVecAdd(o->moby->position, (&o->motion), v);
}
